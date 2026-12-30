// Functions of game/magic/JetpackEffect in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Setting.h"
#include "BSTEventSink.h"
#include "NiPoint3.h"
#include <math.h>
#include "NiPoint3A.h"
#include "BSTSingletonImplicit.h"
#include "AIProcess.h"
#include "types/bhkCharacterController.h"
#include "ActorValue.h"
#include "types/ActiveEffect.h"
#include "types/ValueModifierEffect.h"
#include "types/JetpackEffect.h"
#include "types/BGSLocation.h"
#include "types/ActorMover.h"
#include "types/BGSKeyword.h"
#include "types/BGSDialogueBranch.h"
#include "types/BSInputEventReceiver.h"
#include "types/InputEvent.h"

// @f4 0x140c60970  game/magic/JetpackEffect.cpp:182
namespace ns_JetpackEffect_HandleEvent {
class ActorValueInfo;
class MenuModeChangeEvent;

// The base of every input event.
class InputEvent
{
public:
    virtual ~InputEvent();
    int eDevice;                         // 0x04
    int deviceID;                        // 0x08
    int eEventType;                      // 0x0C
    InputEvent* pNext;                   // 0x18
    unsigned int uiTimeCode;             // 0x20
    mutable int eHandled;                // 0x24
};

class IDEvent : public InputEvent
{
public:
    void* userEvent;                     // 0x28
    int iIDCode;                         // 0x30
    bool bDisabled;                      // 0x34
};

class ButtonEvent : public IDEvent
{
public:
    float fValue;                        // 0x38
    float fHeldDownSecs;                 // 0x3C

    // pressed this frame / released this frame
    bool IsPressed() const { return fValue != 0.0f && fHeldDownSecs == 0.0f; }
    bool IsUp() const { return fValue == 0.0f && fHeldDownSecs >= 0.0f; }
};

// Owner of an object's actor values (the player's sits at Actor + 0x58).
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(ActorValueInfo const& arInfo) const;            // slot 1
    virtual float GetPermanentActorValue(ActorValueInfo const& arInfo) const;   // slot 2
};

// The part of a referenceable form that precedes the actor value owner (0x00..0x58).
class TESObjectREFRHead
{
public:
    virtual void QDeleteThis();
    void* unk008;                       // 0x008
    void* unk010;                       // 0x010
    void* unk018;                       // 0x018
    void* unk020;                       // 0x020
    void* unk028;                       // 0x028
    void* unk030;                       // 0x030
    void* unk038;                       // 0x038
    void* unk040;                       // 0x040
    void* unk048;                       // 0x048
    void* unk050;                       // 0x050
};

class TESObjectREFR : public TESObjectREFRHead, public ActorValueOwner
{
public:
    virtual void QDeleteThis();
    ActorValueOwner* GetActorValueOwner() { return this; }
};

class TESObjectCELL;
class TESBoundObject;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
class TESForm;
class MovementControllerNPC;
class TESPackage;
class CombatController;
class TESFaction;
class CastPowerItem;
class TESRace;
class Perks;
class BipedAnim;
class Actor : public TESObjectREFR
{
public:
    bool IsJumping() const;           // Actor::IsJumping
    bool IsFalling() const;           // Actor::IsFalling

    void* unk060;                       // 0x060
    void* unk068;                       // 0x068
    void* unk070;                       // 0x070
    void* unk078;                       // 0x078
    void* unk080;                       // 0x080
    void* unk088;                       // 0x088
    void* unk090;                       // 0x090
    void* unk098;                       // 0x098
    void* unk0a0;                       // 0x0A0
    void* unk0a8;                       // 0x0A8
    void* unk0b0;                       // 0x0B0
    TESObjectCELL* pParentCell;                       // 0x0B8
    void* unk0c0;                       // 0x0C0
    void* unk0c8;                       // 0x0C8
    void* unk0d0;                       // 0x0D0
    void* unk0d8;                       // 0x0D8
    TESBoundObject* data_pObjectReference;                       // 0x0E0
    void* unk0e8;                       // 0x0E8
    LOADED_REF_DATA* pLoadedData;                       // 0x0F0
    BGSInventoryList* pInventoryList;                       // 0x0F8
    ExtraDataList* spExtraList_pPtr;                       // 0x100
    void* unk108;                       // 0x108
    void* unk110;                       // 0x110
    void* pPostUpdateDispelList;                       // 0x118
    void* unk120;                       // 0x120
    void* unk128;                       // 0x128
    void* unk130;                       // 0x130
    void* unk138;                       // 0x138
    void* unk140;                       // 0x140
    void* unk148;                       // 0x148
    void* unk150;                       // 0x150
    void* unk158;                       // 0x158
    void* unk160;                       // 0x160
    void* unk168;                       // 0x168
    void* unk170;                       // 0x170
    void* pSinksA_pBuffer;                       // 0x178
    void* unk180;                       // 0x180
    void* unk188;                       // 0x188
    void* unk190;                       // 0x190
    void* unk198;                       // 0x198
    void* unk1a0;                       // 0x1A0
    void* unk1a8;                       // 0x1A8
    void* unk1b0;                       // 0x1B0
    void* unk1b8;                       // 0x1B8
    void* unk1c0;                       // 0x1C0
    void* unk1c8;                       // 0x1C8
    void* unk1d0;                       // 0x1D0
    void* unk1d8;                       // 0x1D8
    void* unk1e0;                       // 0x1E0
    void* unk1e8;                       // 0x1E8
    void* unk1f0;                       // 0x1F0
    void* unk1f8;                       // 0x1F8
    void* pPendingUnregistersA_pBuffer;                       // 0x200
    void* unk208;                       // 0x208
    void* unk210;                       // 0x210
    void* unk218;                       // 0x218
    void* unk220;                       // 0x220
    void* unk228;                       // 0x228
    void* unk230;                       // 0x230
    void* unk238;                       // 0x238
    void* pPendingRegistersA_pBuffer;                       // 0x240
    void* unk248;                       // 0x248
    void* unk250;                       // 0x250
    void* unk258;                       // 0x258
    void* unk260;                       // 0x260
    void* unk268;                       // 0x268
    void* unk270;                       // 0x270
    void* unk278;                       // 0x278
    void* unk280;                       // 0x280
    void* unk288;                       // 0x288
    void* unk290;                       // 0x290
    void* unk298;                       // 0x298
    void* unk2a0;                       // 0x2A0
    void* unk2a8;                       // 0x2A8
    void* unk2b0;                       // 0x2B0
    void* unk2b8;                       // 0x2B8
    void* unk2c0;                       // 0x2C0
    void* unk2c8;                       // 0x2C8
    void* unk2d0;                       // 0x2D0
    void* unk2d8;                       // 0x2D8
    void* unk2e0;                       // 0x2E0
    void* unk2e8;                       // 0x2E8
    TESForm* pEditorLocForm;                       // 0x2F0
    BGSLocation* pEditorLocation;                       // 0x2F8
    AIProcess* pCurrentProcess;                       // 0x300
    ActorMover* pActorMover;                       // 0x308
    BGSKeyword* pSpeakingAnimArchType;                       // 0x310
    MovementControllerNPC* spMovementController_pPtr;                       // 0x318
    TESPackage* pInitialPackage;                       // 0x320
    CombatController* pCombatController;                       // 0x328
    TESFaction* pVendorFaction;                       // 0x330
    void* AVStorage_BaseValuesA_pBuffer;                       // 0x338
    void* unk340;                       // 0x340
    void* unk348;                       // 0x348
    void* AVStorage_ModifiersA_pBuffer;                       // 0x350
    void* unk358;                       // 0x358
    void* unk360;                       // 0x360
    void* unk368;                       // 0x368
    BGSDialogueBranch* pExclusiveBranch;                       // 0x370
    void* unk378;                       // 0x378
    void* unk380;                       // 0x380
    void* unk388;                       // 0x388
    void* unk390;                       // 0x390
    void* unk398;                       // 0x398
    void* unk3a0;                       // 0x3A0
    void* unk3a8;                       // 0x3A8
    void* unk3b0;                       // 0x3B0
    void* unk3b8;                       // 0x3B8
    void* unk3c0;                       // 0x3C0
    void* unk3c8;                       // 0x3C8
    void* unk3d0;                       // 0x3D0
    void* unk3d8;                       // 0x3D8
    void* unk3e0;                       // 0x3E0
    void* unk3e8;                       // 0x3E8
    void* unk3f0;                       // 0x3F0
    void* unk3f8;                       // 0x3F8
    void* unk400;                       // 0x400
    CastPowerItem* pCastPowerItems;                       // 0x408
    TESForm* pSelectedPower;                       // 0x410
    TESRace* pRace;                       // 0x418
    Perks* pPerks;                       // 0x420
    BipedAnim* spBiped_pPtr;                       // 0x428
    void* unk430;                       // 0x430
    unsigned int PerkArrayLock_uiLock;                   // 0x438
    unsigned int uiFlags;                   // 0x43C
};

// The player's form.
class PlayerCharacter : public Actor
{
};

// Reference-count policy of BSTSmartPointer: the object carries the count itself.
class BSTSmartPointerIntrusiveRefCount {};

// A smart pointer whose pointee holds the reference count.
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* operator->() const
    {
        return pData;
    }

    T* pData;                       // 0x00
};

extern SettingT<GameSettingCollection> fJetpackMinFuelRequired;

extern BSTSmartPointer<PlayerCharacter, BSTSmartPointerIntrusiveRefCount> pPlayer_2;   // the player


// Handles input events of one user.
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(InputEvent const* apEvent);
    virtual void HandleEvent(ButtonEvent const* apEvent);

    bool InputEventHandlingEnabled;     // 0x08
};

class BSInputEventSingleUser : public BSInputEventReceiver, public BSInputEventUser
{
};

// An effect that modifies an actor value.
class NiNode;
class MagicItem;
class EffectItem;
class MagicTarget;
class ValueModifierEffect
{
public:
    virtual ~ValueModifierEffect();
    void* unk008;                       // 0x008
    void* unk010;                       // 0x010
    ActiveEffect* HitEffectController_pEffect;                       // 0x018
    void* unk020;                       // 0x020
    void* unk028;                       // 0x028
    void* unk030;                       // 0x030
    void* unk038;                       // 0x038
    NiNode* spSourceNode_m_pObject;                       // 0x040
    MagicItem* pSpell;                       // 0x048
    EffectItem* pEffect;                       // 0x050
    MagicTarget* pTarget;                       // 0x058
    TESBoundObject* pSource;                       // 0x060
    void* pHitEffects;                       // 0x068
    MagicItem* pDisplacementSpell;                       // 0x070
    void* unk078;                       // 0x078
    void* unk080;                       // 0x080
    void* unk088;                       // 0x088
    void* unk090;                       // 0x090

    ActorValueInfo const* pWhichActorValue;   // 0x98
    float fLastAVDelta;                  // 0xA0
    unsigned int unkA4;                  // 0xA4
};

// src: PC_PDB_2019 0x140c60970 (JetpackEffect: ValueModifierEffect, BSInputEventSingleUser at 0xA8,
// BSTEventSink<MenuModeChangeEvent> at 0xC8)
class JetpackEffect : public ValueModifierEffect, public BSInputEventSingleUser,
                     public BSTEventSink<MenuModeChangeEvent>
{
public:
    virtual void HandleEvent(ButtonEvent const* apEvent);
    void JetpackStart();                 // JetpackStart
    void JetpackEffect_JetpackStop();                 // JetpackStop

    float fVelocityModAccumulated;      // 0xD0
    float fJetpackActiveTime;           // 0xD4
    bool bJetpackThrustActive;          // 0xD8
    void* JetpackThrustSound;           // 0xE0
};

inline bool IsFlag31Set(unsigned int auiFlags) { return (auiFlags >> 31) & 1; }

// The Jump button: pressed while the player is jumping or falling (and not held back by actor flag 31), it starts
// the jetpack when the fuel actor value is above fJetpackMinFuelRequired percent of its permanent value; let go,
// it stops a running jetpack. The event is always marked handled.
// src: PC_PDB_2019 0x140c60970
void JetpackEffect::HandleEvent(ButtonEvent const* apEvent)
{
    if (apEvent->IsPressed())
    {
        if (pPlayer_2->IsJumping() || pPlayer_2->IsFalling())
        {
            if (!IsFlag31Set(pPlayer_2->uiFlags))
            {
                ActorValueOwner* pOwner = pPlayer_2->GetActorValueOwner();
                const ActorValueInfo* pAV = pWhichActorValue;
                const float fMinFuelRequired = fJetpackMinFuelRequired.uValue.f;
                const float fFuel = pOwner->GetActorValue(*pAV);
                if (fFuel > pOwner->GetPermanentActorValue(*pAV) * 0.01f * fMinFuelRequired)
                {
                    JetpackStart();
                }
            }
        }
    }
    else if (apEvent->IsUp() && bJetpackThrustActive)
    {
        JetpackEffect_JetpackStop();
    }
    apEvent->eHandled = ::InputEvent::HR_HANDLED_CONTINUE;
}
}   // namespace ns_JetpackEffect_HandleEvent

// @f4 0x140c60eb0  game/magic/JetpackEffect.cpp:87
namespace ns_JetpackEffect_Update {
class JetpackController;
class JetpackTargetActor;
class JetpackSinkSource;

// src: reasoned layout from this function: the character controller (its state at +0x2A0)
struct bhkCharacterController {
    uint8_t unk000[0x2a0];
    uint8_t state[8];   // 2A0
};

// src: RTTI (.?AVJetpackEffect@@, an ActiveEffect); fields from this function
struct JetpackEffect {
    uint8_t unk00[0xa8];
    uint8_t sinkA8[0x2c];   // A8 (its event-sink base)
    float fJetpackActiveTime;            // D4 (time left)
    bool bJetpackThrustActive;             // D8
};

extern JetpackSinkSource* BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;                              // the event source
JetpackTargetActor* ValueModifierEffect_GetTarget(JetpackEffect* effect);   // the effect's target actor
bhkCharacterController* Actor_GetCharController(JetpackTargetActor* actor);      // the actor's character controller
void BSInputEventQueue_StartInputProcessing(JetpackSinkSource* source, void* sink);            // registers the effect's sink
int32_t hknpCharacterContext_getState(void* state);                                   // the controller's state
void JetpackEffect_UpdateJetpack(JetpackEffect* effect, float* time);     // the in-flight update
void JetpackEffect_JetpackStop(JetpackEffect* effect);                  // the step when +0xD8 is set

// src: RTTI (slot 5 of JetpackEffect's vtable); the function's name is not known. Registers the effect's sink, then
// runs the in-flight update in controller state 6, or (on the ground, state 0, with time left) ends the boost.
void JetpackEffect_Update(JetpackEffect* effect, float afSecondsElapsed)
{
    bhkCharacterController* controller = ValueModifierEffect_GetTarget(effect) ? Actor_GetCharController(ValueModifierEffect_GetTarget(effect)) : 0;
    BSInputEventQueue_StartInputProcessing(BSTSingletonSDMBase_pinstanceS_BSInputEventQueue, effect ? effect->sinkA8 : 0);
    if (!controller) {
        return;
    }
    if (hknpCharacterContext_getState(controller->state) == 6) {
        JetpackEffect_UpdateJetpack(effect, &afSecondsElapsed);
        return;
    }
    if (hknpCharacterContext_getState(controller->state) == 0 && 0.0f < effect->fJetpackActiveTime) {
        if (effect->bJetpackThrustActive) {
            JetpackEffect_JetpackStop(effect);
        }
        effect->fJetpackActiveTime = 0.0f;
    }
}
}   // namespace ns_JetpackEffect_Update

// @f4 0x140c61110  game/magic/JetpackEffect.cpp:299
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS

class ActorValueInfo;
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&) const;
    virtual float GetBaseActorValue(const ActorValueInfo&) const;
    virtual void SetBaseActorValue(const ActorValueInfo&, float);
    virtual void ModBaseActorValue(const ActorValueInfo&, float);
    virtual void ModActorValue(unsigned, const ActorValueInfo&, float);
};
class Actor {
public:
    char referenceState[0x58];
    ActorValueOwner actorValues;
    bhkCharacterController* GetCharController() const;
};
namespace PowerArmor {
    bool QActorInPowerArmor(const Actor&);
    ActorValueInfo* GetBatteryDamageRateValue();
}
extern Actor* pPlayer_2;
extern const NiPoint3 NiPoint3_ZERO;
extern SettingT<GameSettingCollection> fJetpackTimeToSustained, fJetpackThrustInital, fJetpackThrustSustained;
extern SettingT<GameSettingCollection> fJetpackDrainIntial, fJetpackDrainSustained, fPowerArmorPowerDrainPerActionPoint;

// src: PC_PDB_2019 0x140c61110
void JetpackEffect::UpdateJetpack(float& afTimeDelta) {
    Actor* actor = GetTarget();
    const ActorValueInfo& value = *pWhichActorValue;
    float current = actor->actorValues.GetActorValue(value);
    float percent = (current / actor->actorValues.GetPermanentActorValue(value)) * 100.0f;
    if (actor->actorValues.GetActorValue(*pWhichActorValue) < 0.0f)
        percent = 0.0f;

    float thrust = 0.0f, factor = 1.0f;
    if (bJetpackThrustActive) {
        if (fJetpackActiveTime < fJetpackTimeToSustained.uValue.f) {
            factor = (fJetpackTimeToSustained.uValue.f - fJetpackActiveTime) / fJetpackTimeToSustained.uValue.f;
            thrust = fJetpackThrustInital.uValue.f * factor + (1.0f - factor) * fJetpackThrustSustained.uValue.f;
        } else
            thrust = fJetpackThrustSustained.uValue.f;
        fJetpackActiveTime += afTimeDelta;
    }
    float drain = fJetpackActiveTime < fJetpackTimeToSustained.uValue.f
        ? fJetpackDrainIntial.uValue.f * factor + (1.0f-factor)*fJetpackDrainSustained.uValue.f
        : fJetpackDrainSustained.uValue.f;
    float baseDrain = drain;
    drain *= (actor->actorValues.GetPermanentActorValue(*pWhichActorValue) * 0.01f);
    if (PowerArmor::QActorInPowerArmor(*actor) && pWhichActorValue == BSTSingletonImplicit<ActorValue>::QInstance().pACTION_POINTS) {
        float damage = (drain-baseDrain)*fPowerArmorPowerDrainPerActionPoint.uValue.f*afTimeDelta;
        if (ActorValueInfo* rate = PowerArmor::GetBatteryDamageRateValue())
            damage *= pPlayer_2->actorValues.GetActorValue(*rate);
        Actor* player = pPlayer_2;
        const ActorValueInfo& battery = *BSTSingletonImplicit<ActorValue>::QInstance().pPOWER_ARMOR_BATTERY;
        player->actorValues.ModActorValue(2, battery, damage);
    }
    fMagnitude = -drain;
    ValueModifierEffect::Update(afTimeDelta);
    if (percent > 0.0f && actor->actorValues.GetActorValue(*pWhichActorValue) <= 0.0f)
        thrust *= fabsf(percent / (GetMagnitude() * afTimeDelta));

    bhkCharacterController* controller = actor->GetCharController();
    if (controller) {
        NiPoint3A vconPos;
        vconPos.x = NiPoint3_ZERO.x;
        vconPos.y = NiPoint3_ZERO.y;
        fVelocityModAccumulated += (thrust - 100.0f) * 6.8693333f * afTimeDelta;
        vconPos.z = fVelocityModAccumulated;
        controller->SetVelocityModifier(vconPos, afTimeDelta);
        if (fVelocityModAccumulated < 0.0f && controller->GetFallDistance() <= 0.0f) {
            vconPos.z = NiPoint3_ZERO.z;
            controller->GetPosition(vconPos);
            controller->fFallStartHeight = vconPos.z;
        }
    }
    if (actor->actorValues.GetActorValue(*pWhichActorValue) <= 0.0f)
        JetpackStop();
}
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
