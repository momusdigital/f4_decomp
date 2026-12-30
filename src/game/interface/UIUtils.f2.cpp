// Functions of game/interface/UIUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Actor.h"
#include "ActorValue.h"
#include "NiPointer_NiTexture.h"
#include "types/EffectItem.h"

// @f4 0x1412c1530  game/interface/UIUtils.cpp:1152
class MagicItem;
namespace EffectArchetypes
{
    enum ArchetypeID : int
    {
        VALUE_MODIFIER = 0,
        STIMPAK = 0x1f
    };
}
class EffectSetting
{
public:
    uint8_t unknown000[0x70];
    unsigned int iFlags;
    uint8_t unknown074[0xd0 - 0x74];
    EffectArchetypes::ArchetypeID eArchetype;
    uint8_t unknown0d4[0xd8 - 0xd4];
    ActorValueInfo* pPrimaryAV;
};
namespace nsStatsMenuUtils
{
    void GetEffectDisplayInfo(MagicItem* apEffectSource, EffectItem* apEffectInfo, float& arMagnitude, float& arDuration);
}
class PlayerCharacter : public Actor
{
};
template <>
class NiPointer<PlayerCharacter>
{
public:
    PlayerCharacter* m_pObject;
};
extern NiPointer<PlayerCharacter> pPlayer;
extern const float real_3c23d70a;
namespace UIUtils
{
    float GetEffectHPGain(MagicItem* apEffectSource, EffectItem* apEffectInfo, float aElapsedTime);
}

// Guess: small accessors, inlined; the argument order of the subtraction below depends on them.
inline const PlayerCharacter* QPlayer() { return pPlayer.m_pObject; }
inline const ActorValueInfo& QHealth() { return *ActorValue::QInstance().pHEALTH; }

// src: PC_PDB_2019 0x1412c1530
float UIUtils::GetEffectHPGain(MagicItem* apEffectSource, EffectItem* apEffectInfo, float aElapsedTime)
{
    // Share of the player's undamaged health that the effect restores; 0 when it does not heal.
    float fResult = 0.0f;
    if (apEffectInfo && apEffectInfo->pEffectSetting)
    {
        float magnitude = 0.0f;
        float duration = 0.0f;
        nsStatsMenuUtils::GetEffectDisplayInfo(apEffectSource, apEffectInfo, magnitude, duration);
        magnitude = magnitude * (duration - aElapsedTime);
        const bool bRestoresOverTime = apEffectInfo->pEffectSetting->eArchetype == EffectArchetypes::VALUE_MODIFIER
            && duration > 0.0f && !((static_cast<unsigned char>(apEffectInfo->pEffectSetting->iFlags >> 1) & 1u) != 0);   // flag bit 1 clear
        if (apEffectInfo->pEffectSetting->eArchetype == EffectArchetypes::STIMPAK)
        {
            fResult = magnitude / duration * real_3c23d70a;
        }
        else
        {
            const ActorValueInfo* pAV = apEffectInfo->pEffectSetting->pPrimaryAV;
            if (ActorValue::QInstance().pHEALTH == pAV && bRestoresOverTime)
            {
                const float healthBeforeDamage = QPlayer()->GetActorValue(QHealth())
                    - QPlayer()->GetModifier(AVM_DAMAGE, QHealth());   // 2: damage
                if (healthBeforeDamage != 0.0f)
                    fResult = magnitude / healthBeforeDamage;
            }
        }
    }
    return fResult;
}
