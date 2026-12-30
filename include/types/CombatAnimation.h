// CombatAnimation: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/TESActionData.h"

class Actor;
class BSFixedString;
class NiPoint3;

class CombatAnimation
{
public:
    // src: PC_PDB_2019
    enum ANIM
    {
        MELEE_ATTACK,
        BASH_ATTACK,
        SPECIAL_ATTACK_LEFT,
        SPECIAL_ATTACK_RIGHT,
        STOP_ATTACK,
        INTERRUPT_ATTACK,
        START_BLOCK,
        STOP_BLOCK,
        PARRY,
        DRAW_BOW,
        RELEASE_BOW,
        LOWER_BOW,
        SNEAK,
        ACTIVATE,
        FIRE,
        START_FIRING,
        STOP_FIRING,
        START_CHARGING,
        FIRE_CHARGE,
        FIRE_RELEASE,
        THROW,
        ENTER_IRONSIGHTS,
        EXIT_IRONSIGHTS,
        COVER_SPRINT_START,
        COVER_SPRINT_STOP,
        INTIMIDATE,
        RELOAD,
        FLIP_THROW,
        MANTLE,
        SHUFFLE,
        EVADE,
        DODGE,
        AOE_ATTACK,
        PANIC,
        COWER,
        REMOVE_TURRET,
        TUNNEL,
        GUN_RELAX,
        GUN_READY,
        HIDE,
        STOP_IDLE,
        ANIM_COUNT,
    };

    bool Check();
    bool Execute();
    bool ExecuteTween(float);
    bool ExecuteTween(const NiPoint3 &);
    static bool CanExecute(Actor *, int);
    bool CanExecute() const;
    bool GetEventData(const BSFixedString &, float &, NiPoint3 &);
    bool GetEventData(const BSFixedString &, float &);
    bool GetTranslation(NiPoint3 &);
    bool GetTranslationForDistance(float, float &, NiPoint3 &);
    bool GetLocationForDistance(float, float &, NiPoint3 &);
    float GetEventTime(const BSFixedString &);
    float GetLength();
    float GetDistance();
    float GetDirection();
    bool FindAnimation(float, float, float, float);
    bool FindAnimation();
    static float CalculateEventTime(const Actor &, const BSFixedString &);
    bool LoadClipData();
    bool CheckAnimation(float, float, float, float);

    TESActionData ActionData;   // 0x0
    __declspec(align(8)) uint8_t ClipData[0x20];   // BSScrapArray<AnimationSystemUtils::UtilsClipData>, 0x60
    int eState;   // 0x80

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetEvent(const BSFixedString &);
};   // 0x88
