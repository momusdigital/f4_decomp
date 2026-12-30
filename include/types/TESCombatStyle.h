// TESCombatStyle: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"
#include "types/CombatStyleCloseRangeData.h"
#include "types/CombatStyleCoverData.h"
#include "types/CombatStyleFlightData.h"
#include "types/CombatStyleGeneralData.h"
#include "types/CombatStyleLongRangeData.h"
#include "types/CombatStyleMeleeData.h"
#include "types/CombatStyleRangedData.h"

class TESFile;

struct CombatStyleCloseRangeData;
struct CombatStyleCoverData;
struct CombatStyleFlightData;
struct CombatStyleGeneralData;
struct CombatStyleLongRangeData;
struct CombatStyleMeleeData;
struct CombatStyleRangedData;
class IDebugText;
class TESCombatStyle : public TESForm
{
public:
    virtual ~TESCombatStyle();
    virtual void InitializeData();
    virtual bool Load(TESFile *);

    CombatStyleGeneralData GeneralData;   // 0x20
    CombatStyleMeleeData MeleeData;   // 0x50
    CombatStyleRangedData RangedData;   // 0x78
    CombatStyleCloseRangeData CloseRangeData;   // 0x7c
    CombatStyleLongRangeData LongRangeData;   // 0xa8
    CombatStyleCoverData CoverData;   // 0xbc
    CombatStyleFlightData FlightData;   // 0xc0
    unsigned int uiFlags;   // 0xe0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const CombatStyleGeneralData *QGeneralData();
    const CombatStyleMeleeData *QMeleeData();
    const CombatStyleRangedData *QRangedData();
    const CombatStyleCloseRangeData *QCloseRangeData();
    const CombatStyleLongRangeData *QLongRangeData();
    const CombatStyleCoverData *QCoverData();
    const CombatStyleFlightData *QFlightData();
    float QOffensiveMult() const;
    float QDefensiveMult() const;
    float QGroupOffensiveMult() const;
    float QAvoidThreatChance() const;
    float QDodgeThreatChance() const;
    float QEvadeThreatChance() const;
    float QMeleeScoreMult() const;
    float QRangedScoreMult() const;
    float QMagicScoreMult() const;
    float QShoutScoreMult() const;
    float QUnarmedScoreMult() const;
    float QStaffScoreMult() const;
    float QAttackIncapacitatedMult() const;
    float QAttackWhenIncapacitatedMult() const;
    float QPowerAttackIncapacitatedMult() const;
    float QPowerAttackBlockingMult() const;
    float QBashMult() const;
    float QBashRecoiledMult() const;
    float QBashAttackMult() const;
    float QBashPowerAttackMult() const;
    float QBlockWhenIncapacitatedMult() const;
    float QSpecialAttackMult() const;
    float QAccuracyMult() const;
    float QCircleMult() const;
    float QFallbackMult() const;
    float QFlankDistanceMult() const;
    float QFlankVarianceMult() const;
    float QStalkTimeMult() const;
    float QStrafeMult() const;
    float QAdjustRangeMult() const;
    float QCrouchMult() const;
    float QWaitMult() const;
    float QRangeMult() const;
    float QCoverSearchDistanceMult() const;
    float QHoverChance() const;
    float QDiveBombChance() const;
    float QGroundAttackChance() const;
    float QHoverTimeMult() const;
    float QGroundAttackTimeMult() const;
    float QPerchAttackChance() const;
    float QPerchAttackTimeMult() const;
    float QFlyingAttackChance() const;
    unsigned int QFlags() const;
    void DisplayDebugText(IDebugText *);
};   // 0xe8
