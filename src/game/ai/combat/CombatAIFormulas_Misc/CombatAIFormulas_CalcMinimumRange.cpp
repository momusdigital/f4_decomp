#include "f4_common.h"
#include "Setting.h"

class Actor;

class CombatState
{
public:
    float GetUnreachableTargetDistance(Actor* apTarget) const;
};

class CombatInventory
{
public:
    float GetMinimumRange() const { return *reinterpret_cast<const float*>(reinterpret_cast<const uint8_t*>(this) + 0x1c8); }
};

class CombatController
{
public:
    void* unk00[9];
    CombatState* pCombatState;
    CombatInventory* pInventory;
};

class ActorState
{
public:
    virtual ~ActorState();

    uint32_t GetFlyState() const { return (uiFlags1 >> 14) & 7; }

    uint32_t uiFlags1;
    uint32_t uiFlags2;
};

class Actor
{
public:
    bool CanMove() const;
    bool IsOnFlyingMount() const;

    const ActorState* GetActorState() const { return reinterpret_cast<const ActorState*>(reinterpret_cast<const uint8_t*>(this) + 0x128); }
    CombatController* GetCombatController() const { return *reinterpret_cast<CombatController* const*>(reinterpret_cast<const uint8_t*>(this) + 0x328); }
};

class CombatAIFormulas
{
public:
    static float CalcMinimumRange(Actor* apActor);
};

extern SettingT<GameSettingCollection> fCombatFlightMinimumRange;

// src: PC_PDB_2019 0x14123ebb0
float CombatAIFormulas::CalcMinimumRange(Actor* apActor)
{
    float fRange = 0.0f;
    if (apActor->GetCombatController())
    {
        fRange = apActor->GetCombatController()->pCombatState->GetUnreachableTargetDistance(0);
        if (!apActor->CanMove())
        {
            float fMinRange = apActor->GetCombatController()->pInventory->GetMinimumRange();
            if (fRange <= fMinRange)
                fRange = fMinRange;
        }
        else if (apActor->GetActorState()->GetFlyState() != 0 || apActor->IsOnFlyingMount())
        {
            float fMinRange = fCombatFlightMinimumRange.uValue.f;
            if (fRange <= fMinRange)
                fRange = fMinRange;
        }
    }
    return fRange;
}
