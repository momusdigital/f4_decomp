// Functions of shared/formulas/MagicFormulas in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <stdint.h>
#include <stddef.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "NiRefObject.h"
#include <string.h>
#include <intrin.h>
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "Setting.h"
#include "ActorValueOwner.h"
#include "types/MagicFormulas.h"
#include "enums/BSContainer.h"
#include "enums/SOUL_LEVEL.h"
#include "types/BGSEntryPoint.h"

// @f4 0x140665b30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MagicFormulas_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool MagicFormulas_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_MagicFormulas_lambda_3917b636_operator_call

// @f4 0x140665b80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicFormulas_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool MagicFormulas_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_MagicFormulas_lambda_4b841932_operator_call

// @f4 0x140665bf0  bsmain/Setting.h:704
namespace ns_MagicFormulas_lambda_b4f61d57_operator_call {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int MagicFormulas_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* apSetting)
{
    if (apSetting != NULL) {
        void* a = apSetting;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace ns_MagicFormulas_lambda_b4f61d57_operator_call

// @f4 0x140665c50  bsmain/Setting.h:728
namespace ns_MagicFormulas_lambda_8070c6ed_operator_call {
// MagicFormulas_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Add();
    virtual void Remove();
    virtual void WriteSetting();
    virtual bool ReadSetting(Item* a_item);  // 20
};

struct Callback {
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t MagicFormulas_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::MagicFormulas_lambda_8070c6ed_operator_call(void* a_key, Item* apSetting)
{
    if (apSetting) {
        *result &= checker->ReadSetting(apSetting);
    }
    return BSContainer::Continue;
}
}   // namespace ns_MagicFormulas_lambda_8070c6ed_operator_call

// @f4 0x140665c90  shared/formulas/MagicFormulas.cpp:270
namespace ns_MagicFormulas_GetMagicEffectCost {
extern "C" float powf_2(float base, float exponent);
extern "C" float real_3f800000;
extern "C" float fMagicAreaBaseCostMult_uValue_str;
extern "C" float fMagicDurMagBaseCostMult_uValue_str;
extern "C" float fMagicCostScale_uValue_str;
extern "C" float fMagicRangeTargetCostMult_uValue_str;

extern "C" float MagicFormulas_GetMagicEffectCost(float afBaseEffectCost, int aiArea, int aiDuration, float afMagnitude, bool abIsRangeTarget, bool abIsConcentration)
{
    float one = real_3f800000;
    float x7 = static_cast<float>(aiArea);
    x7 = x7 * fMagicAreaBaseCostMult_uValue_str;
    if (!(x7 > one)) {
        x7 = one;
    }
    float x3 = afMagnitude;
    if (!(x3 > one)) {
        x3 = one;
    }
    float x0;
    if (!abIsConcentration && aiDuration >= 1) {
        x0 = static_cast<float>(aiDuration) * fMagicDurMagBaseCostMult_uValue_str;
    } else {
        x0 = one;
    }
    float x1 = fMagicCostScale_uValue_str;
    x0 = powf_2(x0 * x3, x1);
    x7 = x7 * afBaseEffectCost;
    x0 = x0 * x7;
    float x6 = one;
    if (abIsRangeTarget) {
        x6 = fMagicRangeTargetCostMult_uValue_str;
    }
    return x6 * x0;
}
}   // namespace ns_MagicFormulas_GetMagicEffectCost

// @f4 0x140665d50  shared/formulas/MagicFormulas.cpp:290

extern "C" float powf(float value, float exponent);

extern float real_3f800000;
extern float fMagicCasterSkillCostBase_uValue_str;
extern float fMagicCasterSkillCostMult_uValue_str;
extern float fMagicCasterPCSkillCostBase_uValue_str;
extern float fMagicCasterPCSkillCostMult_uValue_str;
extern float fMagicSkillCostScale_uValue_str;
extern float fMagicPCSkillCostScale_uValue_str;


float MagicFormulas::AdjustMagicSpellCost(ActorValueOwner* node, float value, int count)
{
    int clamped = count > 0 ? count : 0;
    float scaledCount = (float)clamped;

    if (node != 0 && node->GetIsPlayerOwner())
    {
        float probability = powf(fMagicCasterPCSkillCostBase_uValue_str * scaledCount, fMagicPCSkillCostScale_uValue_str);
        float adjustedValue = fMagicCasterPCSkillCostMult_uValue_str * value;
        return (real_3f800000 - probability) * adjustedValue;
    }
    else
    {
        float probability = powf(fMagicCasterSkillCostBase_uValue_str * scaledCount, fMagicSkillCostScale_uValue_str);
        float adjustedValue = fMagicCasterSkillCostMult_uValue_str * value;
        return (real_3f800000 - probability) * adjustedValue;
    }
}


// @f4 0x140665df0  shared/formulas/MagicFormulas.cpp:313

extern "C" float fMagicEnchantmentChargeMult_uValue_str;
extern "C" float fMagicEnchantmentChargeBase_uValue_str;

float MagicFormulas::GetEnchantmentCharge(float scalar)
{
    float multiplier = fMagicEnchantmentChargeMult_uValue_str;
    float offset = fMagicEnchantmentChargeBase_uValue_str;

    float result = (scalar * multiplier) + offset;

    return result;
}


// @f4 0x140665e10  shared/formulas/MagicFormulas.cpp:326
extern float real_3f800000;
extern float fMagicExplosionPowerMult_uValue_str;
extern float fMagicExplosionPowerBase_uValue_str;
extern float fMagicExplosionAgilityMult_uValue_str;

float MagicFormulas_CheckExplosionStrength(int a, int b, float c, int d)
{
    float factor = real_3f800000;
    if (b > 0) {
        float fb = (float)b;
        float ratio = c / fb;
        factor -= ratio * ratio;
    }
    float result = fMagicExplosionPowerMult_uValue_str * factor * (float)a;
    result += fMagicExplosionPowerBase_uValue_str;
    result -= (float)d * fMagicExplosionAgilityMult_uValue_str;
    return result;
}

// @f4 0x140665e70  shared/formulas/MagicFormulas.cpp:358
extern volatile float real_3c23d70a;
extern float fMagickaReturnMult_uValue_str;
extern float fMagickaReturnBase_uValue_str;
// src: PC_PDB_2019 0x140665e70
float MagicFormulas_CalcMagickaReturn(int aiWillpower, int aiStuntedMagicka, float afMaxMagicka)
{
    if (aiStuntedMagicka > 0) return 0.0f;
    float scaled = afMaxMagicka * real_3c23d70a;
    return (static_cast<float>(aiWillpower) * fMagickaReturnMult_uValue_str + fMagickaReturnBase_uValue_str) * scaled;

}

// @f4 0x140665eb0  shared/formulas/MagicFormulas.cpp:368

extern float fWortcraftChanceIntDenom_uValue_str;
extern float fWortcraftChanceLuckDenom_uValue_str;

float MagicFormulas::GetWortcraftChance(int first, int second, int third)
{
    float firstValue = (float)first;
    float secondValue = (float)second;
    float thirdValue = (float)third;
    return thirdValue * fWortcraftChanceIntDenom_uValue_str + firstValue + secondValue * fWortcraftChanceLuckDenom_uValue_str;
}


// @f4 0x140665ef0  shared/formulas/MagicFormulas.cpp:383
namespace ns_MagicFormulas_GetWortcraftEffectStrength {
extern "C" float fWortAlchmult_uValue_str;
extern "C" float fWortStrMult_uValue_str;

extern "C" float MagicFormulas_GetWortcraftEffectStrength(float afAlchemyLuckModded)
{
    float multiplier = fWortAlchmult_uValue_str;
    float scale = fWortStrMult_uValue_str;

    float result = (afAlchemyLuckModded * multiplier) * scale;

    return result;
}
}   // namespace ns_MagicFormulas_GetWortcraftEffectStrength

// @f4 0x140665f10  shared/formulas/MagicFormulas.cpp:396
// truncates a float toward zero
int MagicFormulas_CalcWortcraftDuration(float value)
{
    return (int)value;
}

// @f4 0x140665f60  shared/formulas/MagicFormulas.cpp:416

extern "C" float fMagicEnchantmentDrainMult_uValue_str;
extern "C" float fMagicEnchantmentDrainBase_uValue_str;

float MagicFormulas::CalcConstantEffectEnchantmentDrain(float scalar)
{
    float multiplier = fMagicEnchantmentDrainMult_uValue_str;
    float offset = fMagicEnchantmentDrainBase_uValue_str;

    float result = (scalar * multiplier) + offset;

    return result;
}


// @f4 0x140665fc0  shared/formulas/MagicFormulas.cpp:436
extern const float fMagicDiseaseTransferMult_uValue_str;
extern const float fMagicDiseaseTransferBase_uValue_str;

// Maps a 0-100 rating (clamped at 100) linearly: the lower the rating, the larger the result.
float MagicFormulas_CalcDiseaseTransferChance(int32_t rating) {
    int32_t clamped = rating < 100 ? rating : 100;
    return static_cast<float>(100 - clamped) * fMagicDiseaseTransferMult_uValue_str + fMagicDiseaseTransferBase_uValue_str;
}

// @f4 0x140665ff0  shared/formulas/MagicFormulas.cpp:490
namespace ns_MagicFormulas_CalcAccumulatingModifierEffectRate {
uint64_t BSTSingletonImplicit_ActorValue_QInstance();

extern float fMagicDefaultAccumulatingModifierEffectRate_uValue_str;
extern float fMagicWardPowerMaxMult_uValue_str;
extern float fMagicWardPowerMaxBase_uValue_str;

float MagicFormulas_CalcAccumulatingModifierEffectRate(uint64_t arActorValue, float afMaximum, float afSkillLevel)
{
    const float value1 = fMagicDefaultAccumulatingModifierEffectRate_uValue_str;
    const uint64_t callResult1 = BSTSingletonImplicit_ActorValue_QInstance();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x270);
    if (!(arActorValue != value3)) {
        const float value4 = fMagicWardPowerMaxMult_uValue_str;
        const float value5 = fMagicWardPowerMaxBase_uValue_str;
        return (((value4 * afSkillLevel) + value5) * afMaximum);
    }
    return value1;
}
}   // namespace ns_MagicFormulas_CalcAccumulatingModifierEffectRate

// @f4 0x140666060  shared/formulas/MagicFormulas.cpp:461
// MagicFormulas_CalcActiveEffectMagnitude: power-curve falloff: scales a_value by a_scale * (distance / range)^exponent,
// with distance clamped at zero. At or beyond the range the value is returned unchanged; a
// negative exponent at a positive distance yields the largest float of the value's sign.

extern float real_7f7fffff;
extern float real_ff7fffff;

float MagicFormulas_CalcActiveEffectMagnitude(float a_value, float a_distance, float a_range, float a_scale, float a_exponent)
{
    if (!(a_distance >= 0.0f)) {
        a_distance = 0.0f;
    }
    if (!(a_distance >= a_range)) {
        if (a_distance > 0.0f && !(a_exponent >= 0.0f)) {
            return a_value > 0.0f ? real_7f7fffff : real_ff7fffff;
        }
        a_value *= powf(a_distance / a_range, a_exponent) * a_scale;
    }
    return a_value;
}

// @f4 0x140666100  shared/formulas/MagicFormulas.cpp:510
extern float fMagicDualCastingTimeMult_uValue_str;
extern float fMagicDualCastingTimeBase_uValue_str;

float MagicFormulas_CalcDualCastingTime(float input, float value)
{
    return fMagicDualCastingTimeMult_uValue_str * value + fMagicDualCastingTimeBase_uValue_str;
}

// @f4 0x140666120  shared/formulas/MagicFormulas.cpp:521
namespace ns_MagicFormulas_CalcDualCastingEffectivenessMult {
extern float fMagicDualCastingEffectivenessMult_uValue_str;
extern float fMagicDualCastingEffectivenessBase_uValue_str;

float MagicFormulas_CalcDualCastingEffectivenessMult(float input, float afSpellCost)
{
    return fMagicDualCastingEffectivenessMult_uValue_str * afSpellCost + fMagicDualCastingEffectivenessBase_uValue_str;
}
}   // namespace ns_MagicFormulas_CalcDualCastingEffectivenessMult

// @f4 0x140666140  shared/formulas/MagicFormulas.cpp:532
namespace ns_MagicFormulas_CalcDualCastCost {
extern const float fMagicDualCastingCostMult_uValue_str;  // scale (1.5)
extern const float fMagicDualCastingCostBase_uValue_str;  // offset (0.0)

// Linear curve using the shared scale and offset constants.
struct ActorValueOwner
{
    float MagicFormulas_CalcDualCastCost(float input) const;
};

// Evaluates the curve at the input.
float ActorValueOwner::MagicFormulas_CalcDualCastCost(float afSpellCost) const
{
    return fMagicDualCastingCostMult_uValue_str * afSpellCost + fMagicDualCastingCostBase_uValue_str;
}
}   // namespace ns_MagicFormulas_CalcDualCastCost

// @f4 0x140666160  shared/formulas/MagicFormulas.cpp:542
namespace ns_MagicFormulas_GetActorSoulLevel {
// The soul level for an actor level against the four threshold settings: 5 for a grand soul (or when asked for
// one), then 4, 3, 2 and 1 down to the lowest threshold.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.


// src: RTTI (Setting), members and getters after CommonLibF4 Settings.h
class Setting
{
public:
    virtual ~Setting();

    float GetFloat() const { return _value.f; }
    uint32_t GetUInt() const { return _value.u; }

    SETTING_VALUE _value;   // 08
    const char* _key;       // 10
};

extern Setting iGrandSoulActorLevel;
extern Setting iGreaterSoulActorLevel;
extern Setting iCommonSoulActorLevel;
extern Setting iLesserSoulActorLevel;

int32_t MagicFormulas_GetActorSoulLevel(uint32_t auiActorLevel, bool abActorIsNPC)
{
    if (abActorIsNPC || auiActorLevel >= iGrandSoulActorLevel.GetUInt())
        return SOUL_GRAND;
    if (auiActorLevel >= iGreaterSoulActorLevel.GetUInt())
        return SOUL_GREATER;
    if (auiActorLevel >= iCommonSoulActorLevel.GetUInt())
        return SOUL_COMMON;
    return auiActorLevel < iLesserSoulActorLevel.GetUInt() ? 1 : 2;
}
}   // namespace ns_MagicFormulas_GetActorSoulLevel

// @f4 0x1406661a0  shared/formulas/MagicFormulas.cpp:563

uint64_t BGSEntryPoint_HandleEntryPoint(uint32_t, uint64_t, uint64_t);

extern uint32_t iMaxPlayerRunes_uValue_str;
extern uint64_t pPlayer_2;

uint32_t MagicFormulas::CalcMaxPlayerRunes()
{
    uint32_t outputValue1;
    const uint32_t value1 = iMaxPlayerRunes_uValue_str;
    const uint64_t value2 = pPlayer_2;
    outputValue1 = value1;
    BGSEntryPoint_HandleEntryPoint(BGSEntryPoint::MODIFY_MAX_PLACEABLE_MINES, value2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value5 = outputValue1;
    return value5;
}


// @f4 0x1406661f0  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool MagicFormulas_lambda_8b73b357_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x140666270  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MagicFormulas_lambda_6599fd09_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool MagicFormulas_lambda_6599fd09_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_MagicFormulas_lambda_6599fd09_operator_call

// @f4 0x140666300  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicFormulas_lambda_702474e9_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool MagicFormulas_lambda_702474e9_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MagicFormulas_lambda_702474e9_operator_call

// @f4 0x140666320  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicFormulas_lambda_702474e9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool MagicFormulas_lambda_702474e9_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MagicFormulas_lambda_702474e9_helper_func_cdecl

// @f4 0x140666390  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicFormulas_lambda_a2b01954_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool MagicFormulas_lambda_a2b01954_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_MagicFormulas_lambda_a2b01954_operator_call

// @f4 0x1406663e0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MagicFormulas_lambda_a2b01954_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x140666440  shared/ai/ActorValue.h:270
namespace ns_ActorValue_QWARD_POWER {
// ActorValue_QWARD_POWER: the pointer at +0x270 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    void*    value;  // 270
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QWARD_POWER()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QWARD_POWER

// @f4 0x142a37c20  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicFormulas {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicFormulas();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicFormulas() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicFormulas);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicFormulas

// @f4 0x142a37c50  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MagicFormulas(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a37c60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MagicFormulas {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MagicFormulas;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MagicFormulas(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MagicFormulas);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MagicFormulas

// @f4 0x142a37c70  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MagicFormulas;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MagicFormulas(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MagicFormulas);
}

// @f4 0x142a37c80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MagicFormulas {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MagicFormulas;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MagicFormulas(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MagicFormulas);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MagicFormulas

// @f4 0x142a37c90  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MagicFormulas {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MagicFormulas;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MagicFormulas(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MagicFormulas);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MagicFormulas

// @f4 0x142a37ca0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_MagicFormulas {
extern float DEG_1_MagicFormulas;
extern float real_41700000;
extern float DEG_15_MagicFormulas;

void init_DEG_15_MagicFormulas()
{
	DEG_15_MagicFormulas = real_41700000 * DEG_1_MagicFormulas;
}
}   // namespace ns_init_DEG_15_MagicFormulas

// @f4 0x142a37cc0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_MagicFormulas;
extern float DEG_1_MagicFormulas;

void init_DEG_1_MagicFormulas()
{
    DEG_1_MagicFormulas = DEG_TO_RAD_MagicFormulas;
}

// @f4 0x142a37ce0  bsanimation/BSSubGraphDataTypes.h:71
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_MagicFormulas {
extern unsigned char EmptyIdentifierSC_MagicFormulas[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MagicFormulas()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_MagicFormulas, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_MagicFormulas

// @f4 0x142a37cf0  shared/formulas/MagicFormulas.cpp:248
namespace ns_init_VANSpellObject {
extern unsigned char VANSpellObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_VANSpellObject();

void init_VANSpellObject()
{
    BGSDefaultObject_ctor(VANSpellObject, "VANSpellObject", 0x19, "Spell used for the VANS perk effect. Should be Concentration on Self.");
    atexit_atonexit(atexit_VANSpellObject);
}
}   // namespace ns_init_VANSpellObject

// @f4 0x142a37e80  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_MagicFormulas {
extern float fHk2BSScaleSC_MagicFormulas;
extern float fBS2HkScaleSC_MagicFormulas;

float init_bhkConvert_fBS2HkScaleSC_MagicFormulas()
{
    fBS2HkScaleSC_MagicFormulas = 1.0f / fHk2BSScaleSC_MagicFormulas;
    return 1.0f / fHk2BSScaleSC_MagicFormulas;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_MagicFormulas

// @f4 0x142a3ae50  bspathfinding/MovementDefines.h:247
extern float DEG_15_MagicFormulas;
extern float fMaxAngleToConsiderForwardC_MagicFormulas;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MagicFormulas()
{
    fMaxAngleToConsiderForwardC_MagicFormulas = DEG_15_MagicFormulas;
}

// @f4 0x142a3ba40  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_MagicFormulas {
extern float DEG_1_MagicFormulas;
extern float fSmallAngleS_MagicFormulas;

void init_Movement_Constants_fSmallAngleS_MagicFormulas()
{
    fSmallAngleS_MagicFormulas = DEG_1_MagicFormulas;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MagicFormulas

// @f4 0x142a3ba60  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MagicFormulas {
extern float DEG_1_MagicFormulas;
extern float fSmallAngleSpeedS_MagicFormulas;

void init_Movement_Constants_fSmallAngleSpeedS_MagicFormulas()
{
    fSmallAngleSpeedS_MagicFormulas = DEG_1_MagicFormulas;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MagicFormulas

// @f4 0x142a3c680  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_MagicFormulas {
extern float fBS2HkScaleSC_MagicFormulas;
extern float vBS2HkScaleSC_MagicFormulas;
extern float vBS2HkScaleSC_m128_f32_1_MagicFormulas;
extern float vBS2HkScaleSC_m128_f32_2_MagicFormulas;

void init_bhkConvert_vBS2HkScaleSC_MagicFormulas()
{
	vBS2HkScaleSC_MagicFormulas = fBS2HkScaleSC_MagicFormulas;
	vBS2HkScaleSC_m128_f32_1_MagicFormulas = fBS2HkScaleSC_MagicFormulas;
	vBS2HkScaleSC_m128_f32_2_MagicFormulas = fBS2HkScaleSC_MagicFormulas;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_MagicFormulas

// @f4 0x142a3c6b0  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_MagicFormulas;
extern float vHk2BSScaleSC_MagicFormulas;
extern float vHk2BSScaleSC_m128_f32_1_MagicFormulas;
extern float vHk2BSScaleSC_m128_f32_2_MagicFormulas;

void init_bhkConvert_vHk2BSScaleSC_MagicFormulas()
{
	vHk2BSScaleSC_MagicFormulas = fHk2BSScaleSC_MagicFormulas;
	vHk2BSScaleSC_m128_f32_1_MagicFormulas = fHk2BSScaleSC_MagicFormulas;
	vHk2BSScaleSC_m128_f32_2_MagicFormulas = fHk2BSScaleSC_MagicFormulas;
}

// @f4 0x142ba66f0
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

// @f4 0x142ba6750
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MagicFormulas {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MagicFormulas()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MagicFormulas

// @f4 0x142ba6760
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MagicFormulas {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MagicFormulas()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MagicFormulas

// @f4 0x142ba6770
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MagicFormulas()
{
}

// @f4 0x142ba6780
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MagicFormulas {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MagicFormulas()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MagicFormulas

// @f4 0x142ba6790
namespace ns_atexit_VANSpellObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VANSpellObject;
void BGSDefaultObject_dtor(void *object);

void atexit_VANSpellObject() { BGSDefaultObject_dtor(&VANSpellObject); }
}   // namespace ns_atexit_VANSpellObject
