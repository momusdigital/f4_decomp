// AiFormulas: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class Actor;
class ActorValueInfo;
class ActorValueOwner;
struct DetectionFormulaData;
class TESActorBase;
class TESClass;
class TESForm;
class TESObjectREFR;

class AiFormulas
{
public:
    static float GetDetectionDistance(int, bool, bool, bool);
    static float CalculateDetectionDistanceAttenuation(float, float);
    static float CalculateDetectionDistanceAttenuation(Actor *, Actor *);
    static bool GetInDetectionExterior(Actor *);
    static void CalculateDetectionEventFormula(DetectionFormulaData &);
    static void CalculateDetectionFormula(Actor &, Actor &, DetectionFormulaData &);
    static float CalculateDetectionRange(const DetectionFormulaData &, float);
    static float CalculateSoundDetectionRange(const DetectionFormulaData &, float);
    static int GetSoundLevelValue(int, float);
    static float GetSpeechChallengeChance(float, int, TESObjectREFR *);
    static float GetBarterValue(float, float, bool, TESObjectREFR *);
    static float GetFollowRadiusFudgeForMultipleFollowers(Actor *, Actor *);
    static int ComputePickpocketSuccess(float, float, unsigned int, float, Actor *, Actor *, TESForm *, bool);
    static float ComputeTimeTillNextWander(int);
    static void ComputeRandomSandboxActivityStartAndDuration(int, float &, float &);
    static float ComputeRandomSandboxSubProcessDuration(float, int);
    static float CalcBleedoutHealth(ActorValueOwner *, TESActorBase *, TESClass *);
    static float AVDeriveFatigueAPMax(const ActorValueOwner *, const ActorValueInfo &);
    static void ModEarnedExperience(float, float &);
    static int GetIntelligenceLevel(unsigned int);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static float RandomHour(float, float);
    static float GetSpeechChallangeXP(int, TESObjectREFR *);
    static float GetWaterKnockdownMult(int);
    static float GetFollowRadiusStop(float);
    static float GetFollowRadiusSlow(float);
    static float GetFollowRadiusStartMoving(float);
    static float GetFollowRadiusMatchSpeed(float);
    static float GetFollowRadiusWalk(float);
    static float ComputeTimeTillNextIdle(int);
    static float AVDeriveUnarmedDamage(const ActorValueOwner *, const ActorValueInfo &);
    static float AVDeriveMeleeDamage(const ActorValueOwner *, const ActorValueInfo &);
    static float AVDeriveRegenRate(const ActorValueOwner *, const ActorValueInfo &);
    static float AVDeriveVoiceRate(const ActorValueOwner *, const ActorValueInfo &);
    static float AVDeriveBowSpeedBonus(const ActorValueOwner *, const ActorValueInfo &);
    static const ActorValueInfo *DetermineStimpakTarget(const Actor &);
    static float AVDeriveActionPoints(const ActorValueOwner *, const ActorValueInfo &);
    static float AVDeriveCarryWeight(const ActorValueOwner *, const ActorValueInfo &);
    static float AVDeriveHealth(const ActorValueOwner *, const ActorValueInfo &);
    static float AVDeriveRadHealthMax(const ActorValueOwner *, const ActorValueInfo &);
};   // 0x1
