// src: MagicCaster_FireProjectile

#include "Actor.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include "types/EffectSetting.h"
#include "types/CombatController.h"

class BGSProjectile;
class bhkPickData;

class EffectItem {
public:
    char pad00[0x10];
    EffectSetting* effectSetting; // +0x10

    int GetArea() const;
};


class MagicCaster {
public:
    virtual ~MagicCaster();
    virtual void Update();
    virtual void CastSpellImmediate();
    virtual void FindTouchTarget();
    virtual void RequestCastImpl();
    virtual void StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl();
    virtual void SpellCast();
    virtual void CheckCast();
    virtual void GetCasterStatsObject();
    virtual void GetCasterAsActor();
    virtual TESObjectREFR* GetCasterStats(Actor*& a_actor); // +0x70 (14)
    virtual void GetMagicNode();
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl();
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast();
    virtual void SetCastingTimerForCharge();
    virtual void GetCastingSource();
    virtual bool IsDualCasting(); // +0xb8 (23)

protected:
    static bool TestProjectilePlacement(const EffectItem& a_item, const bhkPickData& a_pickData);
    bool FireProjectile(
        BGSProjectile* a_projectile,
        TESObjectREFR* a_casterRef,
        CombatController* a_combatController,
        const NiPoint3& a_origin,
        float a_heading,
        float a_pitch,
        int a_area,
        const bhkPickData* a_pickData);

    bool FireProjectile(EffectItem* a_item, const NiPoint3& a_origin, const bhkPickData* a_pickData);
};

extern float Actor_GetLooking(const Actor* a_actor);

bool MagicCaster::FireProjectile(EffectItem* apEffect, const NiPoint3& arOrigin, const bhkPickData* apPickData)
{
    Actor* pcasterActor = nullptr;
    TESObjectREFR* refr = GetCasterStats(pcasterActor);
    CombatController* combat = nullptr;
    float heading;
    float pitch;
    if (pcasterActor) {
        combat = pcasterActor->pCombatController;
        heading = (*(float(**)(Actor*))(*(unsigned __int64*)pcasterActor + 0x638))(pcasterActor);
        pitch = Actor_GetLooking(pcasterActor);
    } else {
        heading = refr->data.Angle.z;
        pitch = refr->data.Angle.x;
    }

    EffectSetting* setting;
    return apEffect &&
           (!apPickData || TestProjectilePlacement(*apEffect, *apPickData)) &&
           ((setting = apEffect->effectSetting),
            FireProjectile(
                setting->GetProjectile(IsDualCasting()),
                refr,
                combat,
                arOrigin,
                heading,
                pitch,
                apEffect->GetArea(),
                apPickData));
}
