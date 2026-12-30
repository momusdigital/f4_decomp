// Functions of shared/tesforms/character/TESFaction in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1405a5510  shared/tesforms/character/TESFaction.cpp:954
// Object whose refresh request is stored as a single bit in its flag word.
struct TESFaction {
    virtual void v00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v05();
    virtual void v06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange(int mode);

    char pad0[0x50];
    uint32_t unusedBits : 3;
    uint32_t pending : 1;
    uint32_t otherBits : 28;
    char pad1[0xa0];
    float fPCEnemyFlagTimeStamp;             // +0xfc
    bool GetPCAnEnemy();
};

extern "C" const float real_7f7fffff;
extern "C" const int iCrimeEnemyCoolDownTimer_uValue_str;
extern "C" const float real_41c00000;
extern "C" void* BSTSingletonSDMBase_pinstanceS_Calendar;
extern "C" void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern "C" void* pPlayer_2;

extern "C" float Calendar_GetDaysPassedExact(void* obj);
extern "C" void ProcessLists_RemoveCrimeFactionCrime(void* a, void* b);
extern "C" void Actor_ClearCachedFactionFightReaction_bool(void* a, bool flag);

bool TESFaction::GetPCAnEnemy()
{
    const bool pending = this->pending != 0;
    do {
        if (!pending)
            break;

        const float v = fPCEnemyFlagTimeStamp;
        if (v != real_7f7fffff) {
            const float adjusted = static_cast<float>(iCrimeEnemyCoolDownTimer_uValue_str) + v;
            const float scaled = Calendar_GetDaysPassedExact(BSTSingletonSDMBase_pinstanceS_Calendar) * real_41c00000;
            if (adjusted >= scaled)
                break;
        }

        this->pending = 0;
        AddChange(2);
        ProcessLists_RemoveCrimeFactionCrime(BSTSingletonSDMBase_pinstanceS_ProcessLists, this);
        Actor_ClearCachedFactionFightReaction_bool(pPlayer_2, true);
        return false;
    } while (false);
    return pending;
}

// @f4 0x1405a60f0  shared/tesforms/character/TESFaction.cpp:553
namespace ns_TESFaction_IsPlayerResistingArrest {
// An object with a timeout stamp at +0xf8; the stamp holds either a recent
// time value or the negative sentinel.  src: reasoned name
struct TESFaction {
    char pad00[0xf8];
    float fResistArrestTimeStamp;  // +0xf8
};

// The current 1.0-scale value and the 300.0 limit used by the timeout test.
// src: reasoned name
extern "C" float AITimer_fTimer;
extern "C" float fResistArrestTimer_uValue_str;

// The manager inspected by Actor_IsInCombatWithGuard.  src: reasoned name
extern "C" void* pPlayer_2;

extern "C" bool TESFaction_GetPCAnEnemy(TESFaction* self);
extern "C" void* Actor_IsInCombatWithGuard(void* manager);

// Reports whether the object may act: the negative sentinel means never, a
// recent stamp means yes, and an expired one is checked against the manager.
// A failed check restamps the object so it stays disabled.  src: reasoned name
extern "C" bool TESFaction_IsPlayerResistingArrest(TESFaction* self)
{
    if (self->fResistArrestTimeStamp == -3.4028234663852886e+38f)
        return false;

    if (!(TESFaction_GetPCAnEnemy(self) && (AITimer_fTimer - self->fResistArrestTimeStamp) < fResistArrestTimer_uValue_str)) {
        if (Actor_IsInCombatWithGuard(pPlayer_2) != NULL)
            return true;
        self->fResistArrestTimeStamp = -3.4028234663852886e+38f;
        return false;
    }
    return true;
}
}   // namespace ns_TESFaction_IsPlayerResistingArrest
