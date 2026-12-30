#include "f4_common.h"
#include "Actor.h"
#include "MagicTarget.h"
#include "BSTSingletonImplicit.h"
#include "types/ActiveEffect.h"

// MagicTarget::GetTargetAsActor (0x140c6cc60); the shared MagicTarget header does not declare it.
Actor* MagicTarget_GetTargetAsActor(MagicTarget* pThis);
inline Actor* GetTargetAsActor(MagicTarget* pTarget) { return MagicTarget_GetTargetAsActor(pTarget); }

class ActorValueInfo
{
public:
    unsigned char pad_0000[0x170];
    unsigned int uiType;            // +0x170 the value's kind; only kinds 0 and 2 are clamped at zero
};

// The engine's table of built-in actor values (a pointer per value).
class ActorValue
{
public:
    unsigned char pad_0000[0xd8];
    ActorValueInfo* pHealth;        // +0xd8
};



// src: PC_PDB_2019 (ValueModifierEffect, 0xa8 bytes)
class ValueModifierEffect : public ActiveEffect
{
protected:
    float CheckAdjustNoNegativeMagnitude(float afMagnitude, Actor* apTarget);

    const ActorValueInfo* pWhichActorValue;   // +0x98
    float fLastAVDelta;                       // +0xa0
};

// ValueModifierEffect::CheckAdjustNoNegativeMagnitude: a negative magnitude is cut so that it cannot drive the target's
// value below zero (health is exempt).
// src: PC_PDB_2019 0x140c8b740
float ValueModifierEffect::CheckAdjustNoNegativeMagnitude(float afMagnitude, Actor* apTarget)
{
    bool bInactive = (uiFlags >> 7) & 1;
    if (!bInactive)
    {
        Actor* pActor;
        if (apTarget)
        {
            pActor = apTarget;
        }
        else
        {
            if (!pTarget)
                return afMagnitude;
            pActor = GetTargetAsActor(pTarget);
        }
        if (pActor)
        {
            if (!(pWhichActorValue->uiType & ~2))
            {
                const ActorValue& rActorValues = BSTSingletonImplicit<ActorValue>::QInstance();
                if (pWhichActorValue != rActorValues.pHealth && !(afMagnitude > 0.0f))
                {
                    float fResult = pActor->GetActorValue(*pWhichActorValue) + afMagnitude;
                    if (!(fResult >= 0.0f))
                        afMagnitude -= fResult;
                }
            }
        }
    }
    return afMagnitude;
}
