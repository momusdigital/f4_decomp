// Functions of game/ai/combat/CombatAIFormulas_RangedMovement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>
#include "shared/CombatRange.h"
#include "types/CombatInventory.h"
#include "types/CombatController.h"
#include "Actor.h"
#include "types/CombatAIFormulas.h"

// @f4 0x141241570  game/ai/combat/CombatAIFormulas_RangedMovement.cpp:167





extern "C" {
    extern float fCombatOptimalMinRangeOffsetMultMin_uValue_str;
    extern float fCombatOptimalMinRangeOffsetMultMid_uValue_str;
    extern float fCombatOptimalMinRangeOffsetMultMax_uValue_str;
    extern float fCombatOptimalMaxRangeOffsetMultMin_uValue_str;
    extern float fCombatOptimalMaxRangeOffsetMultMid_uValue_str;
    extern float fCombatOptimalMaxRangeOffsetMultMax_uValue_str;
    extern float fCombatOptimalMinRangeOffsetMin_uValue_str;
    extern float fCombatOptimalMaxRangeOffsetMin_uValue_str;
    extern const float real_7f7fffff;

    void CombatAIFormulas_CalcActiveOptimalRanges(Actor* apActor, const NiPoint3& arTargetLocation, CombatRange& arOptimalRange);
    float CombatAIFormulas_CalcOffensiveMultOffset(Actor* apActor);
    float CombatAIFormulas_Interpolate_3(float a, float b, float c, float d);
}

// src: PC_PDB_2019 0x141241570
void CombatAIFormulas::CalcOptimalRanges(Actor* apActor, const NiPoint3& arTargetLocation, CombatRange& arOptimalRange)
{
    CombatAIFormulas_CalcActiveOptimalRanges(apActor, arTargetLocation, arOptimalRange);
    float rangeDifference = arOptimalRange.fMaxRange - arOptimalRange.fMinRange;
    float offensiveMultOffset = CombatAIFormulas_CalcOffensiveMultOffset(apActor);
    float minRangeOffsetMult = CombatAIFormulas_Interpolate_3(offensiveMultOffset, fCombatOptimalMinRangeOffsetMultMin_uValue_str, fCombatOptimalMinRangeOffsetMultMid_uValue_str, fCombatOptimalMinRangeOffsetMultMax_uValue_str);
    float maxRangeOffsetMult = CombatAIFormulas_Interpolate_3(offensiveMultOffset, fCombatOptimalMaxRangeOffsetMultMin_uValue_str, fCombatOptimalMaxRangeOffsetMultMid_uValue_str, fCombatOptimalMaxRangeOffsetMultMax_uValue_str);
    float maxRangeOffsetMin = fCombatOptimalMaxRangeOffsetMin_uValue_str;
    float minRange = arOptimalRange.fMinRange;
    float maxRange = arOptimalRange.fMaxRange;
    float maxRangeOffset = maxRangeOffsetMult * rangeDifference;
    if (maxRangeOffset > maxRangeOffsetMin)
    {
    }
    else
        maxRangeOffset = maxRangeOffsetMin;
    float adjustedMaxRange = maxRange - maxRangeOffset;
    if (adjustedMaxRange > minRange)
    {
    }
    else
        adjustedMaxRange = minRange;
    arOptimalRange.fMaxRange = adjustedMaxRange;
    float minRangeOffsetMin = fCombatOptimalMinRangeOffsetMin_uValue_str;
    float minRangeOffset = minRangeOffsetMult * rangeDifference;
    if (minRangeOffset > minRangeOffsetMin)
    {
    }
    else
        minRangeOffset = minRangeOffsetMin;
    float adjustedMinRange = minRangeOffset + minRange;
    if (adjustedMinRange >= adjustedMaxRange)
        adjustedMinRange = adjustedMaxRange;
    arOptimalRange.fMinRange = adjustedMinRange;

    CombatController* pCombatController = apActor->pCombatController;
    float inventoryMaxRange;
    if (pCombatController != nullptr)
    {
        CombatInventory* pCombatInventory = pCombatController->pCombatInventory;
        float detectionRange = pCombatInventory->fDetectionRange;
        inventoryMaxRange = pCombatInventory->fMaxRange;
        if (inventoryMaxRange >= detectionRange)
            inventoryMaxRange = detectionRange;
    }
    else
    {
        inventoryMaxRange = real_7f7fffff;
    }
    if (adjustedMaxRange >= inventoryMaxRange)
        adjustedMaxRange = inventoryMaxRange;
    arOptimalRange.fMaxRange = adjustedMaxRange;
    if (adjustedMinRange < adjustedMaxRange)
        arOptimalRange.fMinRange = adjustedMinRange;
    else
        arOptimalRange.fMinRange = adjustedMaxRange;
}

// @f4 0x1412416b0  game/ai/combat/CombatAIFormulas_RangedMovement.cpp:188
namespace ns_CombatAIFormulas_CalcActiveOptimalRanges {
extern float fCombatOptimalActiveMinimumRangeMin_uValue_str;
extern float fCombatOptimalActiveMinimumRangeMid_uValue_str;
extern float fCombatOptimalActiveMinimumRangeMax_uValue_str;
extern float fCombatOptimalActiveRangeActorOffset_uValue_str;
extern float fCombatOptimalActiveMinRangeOffset_uValue_str;
extern float fCombatOptimalActiveMaxRangeOffset_uValue_str;
extern float fCombatOptimalActiveMinRangeMult_uValue_str;
extern float fCombatOptimalActiveMaxRangeMax_uValue_str;
extern float fCombatActiveOptimalRangeTargetHeightMult_uValue_str;
extern float fCombatActiveOptimalRangeMaxRangeOffset_uValue_str;

float CombatAIFormulas_Interpolate_3(float value, float a, float b, float c);





inline float Unknown_Max(float a, float b)
{
    return a > b ? a : b;
}

inline float Unknown_Min(float a, float b)
{
    return a < b ? a : b;
}

class Actor {
public:
    float CombatAIFormulas_CalcOffensiveMultOffset();

    float GetLimit() const
    {
        if (pCombatController) {
            CombatInventory* data = pCombatController->pCombatInventory;
            return Unknown_Min(data->fMaxRange, data->fDetectionRange);
        }
        return FLT_MAX;
    }

    void CombatAIFormulas_CalcActiveOptimalRanges(const NiPoint3* point, CombatRange* range);

    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t pParentCell;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    float data_Location_z;
    uint32_t unkDC;
    uint64_t data_pObjectReference;
    uint64_t unkE8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t pPostUpdateDispelList;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t pEditorLocForm;
    uint64_t pEditorLocation;
    uint64_t pCurrentProcess;
    uint64_t pActorMover;
    uint64_t pSpeakingAnimArchType;
    uint64_t spMovementController;
    uint64_t pInitialPackage;
    CombatController* pCombatController;
};

// Works out the height range from the holder's data and the point's height, then clamps it to the limit.
void Actor::CombatAIFormulas_CalcActiveOptimalRanges(const NiPoint3* arTargetLocation, CombatRange* arOptimalRange)
{
    if (pCombatController) {
        CombatInventory* data = pCombatController->pCombatInventory;
        float low = CombatAIFormulas_Interpolate_3(CombatAIFormulas_CalcOffensiveMultOffset(), fCombatOptimalActiveMinimumRangeMin_uValue_str, fCombatOptimalActiveMinimumRangeMid_uValue_str, fCombatOptimalActiveMinimumRangeMax_uValue_str);
        low = Unknown_Max(low, Unknown_Max(fCombatOptimalActiveRangeActorOffset_uValue_str + data->fActorExtents, data->fActorCollisionExtents));
        float top = Unknown_Max(data->fMaxRange - fCombatActiveOptimalRangeMaxRangeOffset_uValue_str, data->fActorCollisionExtents);
        low = Unknown_Max(low, (arTargetLocation->z - data_Location_z) * fCombatActiveOptimalRangeTargetHeightMult_uValue_str);
        low = Unknown_Min(low, top);
        float high = Unknown_Min(fCombatOptimalActiveMaxRangeOffset_uValue_str + data->fOptimalMaxRange, fCombatOptimalActiveMaxRangeMax_uValue_str);
        arOptimalRange->fMaxRange = high;
        float value = Unknown_Max(data->fOptimalMinRange - fCombatOptimalActiveMinRangeOffset_uValue_str - low, 0.0f) * fCombatOptimalActiveMinRangeMult_uValue_str + low;
        value = Unknown_Min(value, high);
        arOptimalRange->fMinRange = value;
        high = Unknown_Min(high, GetLimit());
        arOptimalRange->fMaxRange = high;
        arOptimalRange->fMinRange = Unknown_Min(value, high);
    }
}
}   // namespace ns_CombatAIFormulas_CalcActiveOptimalRanges
