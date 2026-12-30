// Functions of game/ai/AIProcess_High in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "Setting.h"
#include <float.h>
#include <math.h>
#include "BSSimpleList.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <emmintrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Actor.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include <new>
#include <utility>
#include "NiAVObject.h"
#include "BSTSingletonImplicit.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "ActorPackage.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "shared/ArrayEqualFunctor.h"
#include "types/MiddleLowProcessData.h"
#include "types/MiddleHighProcessData.h"
#include "types/BGSWorldLocation.h"
#include "IAnimationGraphManagerHolder.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/ExtraDataList.h"
#include "types/BGSKeyword.h"
#include "types/AttractionObjectLOSManager.h"
#include "types/HighProcessData.h"
#include "types/CombatGroup.h"
#include "types/LOADED_REF_DATA.h"
#include "enums/BUMP_TYPE.h"

// @f4 0x140e3bf70  game/ai/AIProcess_High.cpp:7154
struct Node
{
    uint8_t unknown000[0x378];
    float unknown378;
    uint8_t unknown37c[4];
    float unknown380;
};

struct Container
{
    uint8_t unknown000[0x10];
    Node* node;
};

void AIProcess_DelayPackAndProcEval(Container* object, float value)
{
    Node* node = object->node;
    if (node != NULL)
    {
        float first = node->unknown378;
        float second = node->unknown380;
        if (first <= value)
            first = value;
        object->node->unknown378 = first;
        if (second <= value)
            second = value;
        object->node->unknown380 = second;
    }
}

// @f4 0x140e44810  game/ai/AIProcess_High.cpp:8293
namespace ns_AIProcess_RespondToSmallBump {
extern float AITimer_fTimer;
extern float real_ff7fffff;
extern float fBumpReactionSmallDelayTime_uValue_str;

struct HighProcessData {
    char pad0[0x2c0];
    union {
        float lastTime;
        uint32_t fBumpTimer;
    };
    int fBumpReactionTimer;
    int eBumped;
};

union FloatBits {
    float f;
    uint32_t u;
};

struct AIProcess {
    char pad0[0x10];
    HighProcessData* pHigh;
    void RespondToSmallBump(Actor* a, Actor* b);
};

void Actor_InitiateBumpReactionPackage(void* a, void* b, uint64_t c, uint64_t d);

void AIProcess::RespondToSmallBump(Actor* apActor, Actor* apBumper)
{
    HighProcessData* inner = pHigh;
    if (inner) {
        if (inner->eBumped != BUMP_TYPE_NONE) {
            float last = inner->lastTime;
            float now = AITimer_fTimer;
            if (last == real_ff7fffff) {
                inner->lastTime = now;
                return;
            }
            if (now - last >= fBumpReactionSmallDelayTime_uValue_str)
                Actor_InitiateBumpReactionPackage(apActor, apBumper, 0, 0);
        } else {
            FloatBits bits;
            bits.f = real_ff7fffff;
            inner->fBumpTimer = bits.u;
        }
    }
}
}   // namespace ns_AIProcess_RespondToSmallBump

// @f4 0x140e44b80  game/ai/AIProcess_High.cpp:8442
namespace ns_AIProcess_FadeOut {
class TESObjectREFR;
// The object that owns the actor.  src: reasoned name
class HighProcessData;
struct AIProcess {
    char pad00[0x10];
    void* pHigh;  // +0x10
    void FadeOut(Actor* unused, TESObjectREFR* target, bool alternate);
};

// The part of the actor this routine touches.  src: reasoned name
struct ActorState {
    char pad00[0x220];
    uint32_t mode;    // +0x220
    float value;      // +0x224
    void* target;     // +0x228
};

// Updates the actor's mode and its target, clamping the value.
// src: reasoned name
void AIProcess::FadeOut(Actor* unused, TESObjectREFR* apRef, bool abTeleport)
{
    if (pHigh == NULL)
        return;

    uint32_t mode = static_cast<ActorState*>(pHigh)->mode;
    if (mode - 5 <= 1)
        return;

    static_cast<ActorState*>(pHigh)->mode = abTeleport ? 4 : 2;

    if (apRef != NULL)
        static_cast<ActorState*>(pHigh)->target = apRef;

    if (!(0.0F < static_cast<ActorState*>(pHigh)->value))
        static_cast<ActorState*>(pHigh)->value = 1.0F;
}
}   // namespace ns_AIProcess_FadeOut

// @f4 0x140e44bf0  game/ai/AIProcess_High.cpp:8475
namespace ns_AIProcess_FadeAndDisable {
extern "C" void Actor_StopMoving(void* self, float value);
extern "C" float real_3f800000;

struct AIProcess {
    uint8_t unk00[0x10];
    uint8_t* pHigh;
};

struct Sub {
    uint8_t unk00[0x220];
    int32_t field220;
    float field224;
    uint64_t field228;
};

extern "C" void AIProcess_FadeAndDisable(AIProcess* self, Actor* apActor)
{
    uint8_t* p = self->pHigh;
    if (p == nullptr) {
        return;
    }
    Sub* sub = reinterpret_cast<Sub*>(p);
    sub->field220 = 5;
    sub = reinterpret_cast<Sub*>(self->pHigh);
    sub->field228 = 0;
    sub = reinterpret_cast<Sub*>(self->pHigh);
    if (!(0.0f < sub->field224)) {
        sub->field224 = 1.0f;
    }
    Actor_StopMoving(apActor, real_3f800000);
}
}   // namespace ns_AIProcess_FadeAndDisable

// @f4 0x140e44c50  game/ai/AIProcess_High.cpp:8459
namespace ns_AIProcess_FadeAndDelete {
extern "C" void Actor_StopMoving(void* self, float value);
extern "C" float real_3f800000;

struct AIProcess {
    uint8_t unk00[0x10];
    void* pHigh;
};

struct Obj {
    uint8_t unk00[0x220];
    int32_t unk220;
    float unk224;
    uint64_t unk228;
};

extern "C" void AIProcess_FadeAndDelete(AIProcess* self, Actor* apActor)
{
    Obj* p = static_cast<Obj*>(self->pHigh);
    if (p != nullptr) {
        p->unk220 = 6;
        p = static_cast<Obj*>(self->pHigh);
        p->unk228 = 0;
        p = static_cast<Obj*>(self->pHigh);
        if (!(0.0f < p->unk224)) {
            p->unk224 = 1.0f;
        }
        void** vtbl = *reinterpret_cast<void***>(apActor);
        reinterpret_cast<void(*)(void*)>(vtbl[0x100])(apActor);
        Actor_StopMoving(apActor, real_3f800000);
    }
}
}   // namespace ns_AIProcess_FadeAndDelete

// @f4 0x140e44cd0  game/ai/AIProcess_High.cpp:8492
namespace ns_AIProcess_FadeUpdate {
class TESBoundObject;
class Actor;

enum PROCESS_TYPE {
    kHighProcess = 0,
};

class TESObjectREFR {
public:
    bool ActivateRef(TESObjectREFR* activator, TESBoundObject* object, int count, bool defaultProcessing,
                     bool fromScript, bool allowOffLimits);
};

struct ActorVirtualFunctions {
    void (*formMethods[0x140 / sizeof(void*)])();
    void (*SetDelete)(TESObjectREFR*, bool);
    void (*referenceMethods[(0x440 - 0x148) / sizeof(void*)])();
    void (*Set3D)(Actor*, NiAVObject*, bool);
    void (*sceneMethods[(0x460 - 0x448) / sizeof(void*)])();
    NiAVObject* (*Get3D)(const TESObjectREFR*);
    void (*actorMethods[(0x7d8 - 0x468) / sizeof(void*)])();
    void (*UpdateAlpha)(Actor*);
};

class Actor : public TESObjectREFR {
public:
    const ActorVirtualFunctions* virtualFunctions;
    void ClearMovementBlockedPackage();
    PROCESS_TYPE GetDesiredProcessLevel() const;
};

class Script {
public:
    static void AddPendingDisabledReference(TESObjectREFR* reference, bool enable);
};

extern Actor* pPlayer_2;
extern float appTimer_fDelta;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern SettingT<GameSettingCollection> fActorTeleportFadeSeconds;
extern SettingT<GameSettingCollection> fPlayerTeleportFadeSeconds;
extern SettingT<GameSettingCollection> fSummonedCreatureFadeOutSeconds;

bool HasOptionalByteAt8Offset4A1(const unsigned char* const* process);
bool TESObjectREFR_GetRefPersists(const TESObjectREFR* reference);  // Tests whether the reference is persistent.
void SetReferenceWantsDelete(TESObjectREFR* reference, bool wantsDelete);

class AIProcess {
public:
    enum FADE_STATE {
        kNoFade,
        kFadeIn,
        kFadeOut,
        kTeleportFadeIn,
        kTeleportFadeOut,
        kFadeAndDisable,
        kFadeAndDelete,
    };

    bool FadeUpdate(Actor* actor, float fadeSeconds);

private:
    struct MiddleHighProcessData {
        uint8_t packageData[0x178];
        uint32_t activationTimestamp;
        uint8_t animationData[0x220 - 0x17c];
        FADE_STATE fadeState;
        float fadeAlpha;
        TESObjectREFR* fadeActivateRef;
        uint8_t processData[0x374 - 0x230];
        float renderedAlpha;
    };

    bool DoesFadeProhibitAction() const
    {
        bool prohibited = false;
        if (middleHigh) {
            switch (middleHigh->fadeState) {
            case kTeleportFadeIn:
            case kTeleportFadeOut:
            case kFadeAndDisable:
            case kFadeAndDelete:
                prohibited = true;
                break;
            }
        }
        return prohibited;
    }

    uint8_t processPrefix[0x10];
    MiddleHighProcessData* middleHigh;
};

// src: PC_PDB_2019 0x140e44cd0
bool AIProcess::FadeUpdate(Actor* apActor, float afFadeDuration)
{
    if (middleHigh) {
        if (middleHigh->fadeState == kNoFade) {
            if (middleHigh->fadeAlpha >= 1.0f) {
                if (middleHigh->renderedAlpha != 1.0f) {
                    apActor->virtualFunctions->UpdateAlpha(apActor);
                }
                return false;
            }
            middleHigh->fadeAlpha = 1.0f;
            apActor->virtualFunctions->UpdateAlpha(apActor);
            return false;
        }

        float alphaStep;
        if (afFadeDuration != 0.0f) {
            alphaStep = appTimer_fDelta / afFadeDuration;
        } else if (apActor == pPlayer_2) {
            alphaStep = appTimer_fDelta / fPlayerTeleportFadeSeconds.uValue.f;
        } else if (HasOptionalByteAt8Offset4A1(reinterpret_cast<const unsigned char* const*>(this)) &&
                   middleHigh->fadeState == kFadeAndDelete) {
            alphaStep = appTimer_fDelta / fSummonedCreatureFadeOutSeconds.uValue.f;
        } else {
            alphaStep = appTimer_fDelta / fActorTeleportFadeSeconds.uValue.f;
        }

        const FADE_STATE fadeState = middleHigh->fadeState;
        if (fadeState == kFadeIn || fadeState == kTeleportFadeIn) {
            middleHigh->fadeAlpha += alphaStep;
            if (middleHigh->fadeAlpha > 1.0f) {
                middleHigh->fadeAlpha = 1.0f;
                middleHigh->fadeState = kNoFade;
            }
        } else if (fadeState == kFadeOut) {
            if (middleHigh->fadeAlpha > 0.0f) {
                middleHigh->fadeAlpha -= alphaStep;
                if (middleHigh->fadeAlpha < 0.0f) {
                    middleHigh->fadeAlpha = 0.0f;
                    middleHigh->fadeActivateRef = nullptr;
                }
            }
        } else if (fadeState == kTeleportFadeOut) {
            if (apActor == pPlayer_2) {
                middleHigh->fadeAlpha = 1.0f;
                TESObjectREFR* reference = middleHigh->fadeActivateRef;
                middleHigh->fadeActivateRef = nullptr;
                if (reference) {
                    reference->ActivateRef(apActor, nullptr, 1, false, false, false);
                }
                middleHigh->fadeState = kNoFade;
                return true;
            }
            middleHigh->fadeAlpha -= alphaStep;
            if (middleHigh->fadeAlpha < 0.0f) {
                middleHigh->fadeAlpha = 0.0f;
                TESObjectREFR* reference = middleHigh->fadeActivateRef;
                middleHigh->fadeActivateRef = nullptr;
                if (reference) {
                    middleHigh->activationTimestamp = BSUntypedPointerHandle_21_5_hNull;
                    apActor->ClearMovementBlockedPackage();
                    reference->ActivateRef(apActor, nullptr, 1, false, false, false);
                }
                if (apActor != pPlayer_2 && apActor->GetDesiredProcessLevel() != kHighProcess) {
                    if (middleHigh) {
                        middleHigh->fadeState = kNoFade;
                    }
                    return true;
                }
                if (middleHigh && middleHigh->fadeState != kFadeAndDisable &&
                    middleHigh->fadeState != kFadeAndDelete) {
                    middleHigh->fadeState = kTeleportFadeIn;
                    middleHigh->fadeActivateRef = nullptr;
                    if (middleHigh->fadeAlpha >= 1.0f) {
                        middleHigh->fadeAlpha = 0.0f;
                    }
                }
            }
        } else if (fadeState == kFadeAndDelete) {
            middleHigh->fadeAlpha -= alphaStep;
            if (middleHigh->fadeAlpha < 0.0f && apActor->virtualFunctions->Get3D(apActor)) {
                middleHigh->fadeAlpha = 0.0f;
                apActor->virtualFunctions->Set3D(apActor, nullptr, true);
                apActor->virtualFunctions->SetDelete(apActor, true);
                if (TESObjectREFR_GetRefPersists(apActor)) {
                    SetReferenceWantsDelete(apActor, true);
                }
            }
        } else if (fadeState == kFadeAndDisable) {
            middleHigh->fadeAlpha -= alphaStep;
            if (middleHigh->fadeAlpha < 0.0f) {
                middleHigh->fadeAlpha = 0.0f;
                Script::AddPendingDisabledReference(apActor, false);
            }
        }
        apActor->virtualFunctions->UpdateAlpha(apActor);
    }
    return DoesFadeProhibitAction();
}
}   // namespace ns_AIProcess_FadeUpdate

// @f4 0x140e47140  game/ai/AIProcess_High.cpp:9925
namespace ns_AIProcess_SetRegenDelay {
class ActorValueInfo;


class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    // Only the type value this function tests is named; the rest are not needed here.
    enum AVType : int32_t {
        AVTYPE_CONDITION = 5
    };

    ActorValueInfo* vtbl;                        // +0x00
    ActorValueInfo* ActionPoints;      // +0x08
    uint64_t pAGGRESSION;
    uint64_t pAGILITY;
    uint64_t pAIM_STABILITY;
    uint64_t pALCHEMY;
    uint64_t pANIMATION_MULT;
    uint64_t pARMOR_PERKS;
    uint64_t pASSISTANCE;
    uint64_t pATTACK_DAMAGE_MULT;
    uint64_t pBLINDNESS;
    uint64_t pBLOCK;
    uint64_t pBLOODY_MESS;
    uint64_t pBOW_SPEED_BONUS;
    uint64_t pBOW_STAGGER_BONUS;
    uint64_t pBRAIN_CONDITION;
    uint64_t pCARRY_WEIGHT;
    uint64_t pCHARISMA;
    uint64_t pCOMBAT_HEALTH_REGEN_MULT;
    uint64_t pCONFIDENCE;
    uint64_t pCRITICAL_CHANCE;
    uint64_t pDAMAGE_RESISTANCE;
    uint64_t pDEAFNESS;
    uint64_t pENCHANTING;
    uint64_t pENDURANCE;
    uint64_t pENDURANCE_CONDITION;
    uint64_t pEXPERIENCE;
    ActorValueInfo* Health;            // +0xd8
    uint64_t pHEAL_RATE_MULT;
    uint64_t pIDLE_CHATTER_TIME_MIN;
    uint64_t pIDLE_CHATTER_TIME_MAX;
    uint64_t pIGNORE_CRIPPLED_LIMBS;
    uint64_t pINTELLIGENCE;
    uint64_t pINVISIBILITY;
    uint64_t pKARMA;
    uint64_t pLEFT_ATTACK_CONDITION;
    uint64_t pLEFT_ITEM_CHARGE;
    uint64_t pLEFT_MOBILITY_CONDITION;
    uint64_t pLEFT_WEAPON_SPEED_MULT;
    uint64_t pLOCKPICKING;
    uint64_t pLUCK;
    uint64_t pMASS;
    uint64_t pMELEE_DAMAGE;
    uint64_t pMORALITY;
    uint64_t pMOVEMENT_NOISE_MULT;
    uint64_t pNIGHT_EYE_BONUS;
    uint64_t pPERCEPTION;
    uint64_t pPERCEPTION_CONDITION;
    uint64_t pPICKPOCKET;
    uint64_t pPOISON_RESISTANCE;
    uint64_t pPOWER_ARMOR_BATTERY;
    uint64_t pPOWER_ARMOR_HEAD_CONDITION;
    uint64_t pPOWER_ARMOR_TORSO_CONDITION;
    uint64_t pPOWER_ARMOR_LEFT_ARM_CONDITION;
    uint64_t pPOWER_ARMOR_RIGHT_ARM_CONDITION;
    uint64_t pPOWER_ARMOR_LEFT_LEG_CONDITION;
    uint64_t pPOWER_ARMOR_RIGHT_LEG_CONDITION;
    uint64_t pRAD_HEALTH_MAX;
    ActorValueInfo* Rads;              // +0x1d0
    uint64_t pFATIGUE_AP_MAX;
    uint64_t pFATIGUE;
    uint64_t pREFLECT_DAMAGE;
    uint64_t pRESTORE_CONDITION_RATE;
    uint64_t pRIGHT_ATTACK_CONDITION;
    uint64_t pRIGHT_ITEM_CHARGE;
    uint64_t pRIGHT_MOBILITY_CONDITION;
    uint64_t pROTATION_SPEED_CONDITION;
    uint64_t pSHIELD_PERKS;
    uint64_t pSHOUT_RECOVERY_MULT;
    uint64_t pSNEAK;
    uint64_t pSPEECHCRAFT;
    uint64_t pSPEED_MULT;
    ActorValueInfo* Stamina;           // +0x240
};

class ActorValueInfo {
public:
    uint64_t unk0;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName_StringData_pData;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t pModifiedCallback__Impl;
    uint64_t cFormEditorID_pString;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t pDerivationFunction__Impl;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t strAbbreviation_StringData_pData;
    uint64_t unk168;
    ActorValue::AVType eAVType;        // +0x170
};

class HighProcessData {
public:
    uint64_t NonMorphChannelsInstance_pInstanceData;
    uint64_t GunState_CollisionRequest_ullData;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t pCurrentShout;
    uint64_t unk50;
    uint32_t fVoiceRecoveryTime;
    float fHealthRegenDelay;           // +0x5c
    float fConditionRegenDelay;        // +0x60
    float fStaminaRegenDelay;          // +0x64
    float fActionPointsRegenDelay;     // +0x68
    float fRadsRegenDelay;             // +0x6c
};

class AIProcess {
public:
    MiddleLowProcessData* pMiddleLow;                  // +0x00
    MiddleHighProcessData* pMiddleHigh;                 // +0x08
    HighProcessData* pHigh;            // +0x10

    void SetRegenDelay(const ActorValueInfo& arInfo, float afValue);
};

extern SettingT<GameSettingCollection> fConditionRegenDelayMax;
extern SettingT<GameSettingCollection> fHealthRegenDelayMax;
extern SettingT<GameSettingCollection> fStaminaRegenDelayMax;
extern SettingT<GameSettingCollection> fActionPointsRegenDelayMax;
extern SettingT<GameSettingCollection> fRadsRegenDelayMax;

// src: PC_PDB_2019 0x140e47140
void AIProcess::SetRegenDelay(const ActorValueInfo& arInfo, float afValue)
{
    if (!pHigh) {
        return;
    }
    if (arInfo.eAVType == ActorValue::AVTYPE_CONDITION) {
        if (afValue == 0.0f || afValue > pHigh->fConditionRegenDelay) {
            float fMax = fConditionRegenDelayMax.uValue.f;
            pHigh->fConditionRegenDelay = afValue < fMax ? afValue : fMax;
        }
    } else if (&arInfo == ActorValue::QInstance().Health) {
        if (afValue == 0.0f || afValue > pHigh->fHealthRegenDelay) {
            float fMax = fHealthRegenDelayMax.uValue.f;
            pHigh->fHealthRegenDelay = afValue < fMax ? afValue : fMax;
        }
    } else if (&arInfo == ActorValue::QInstance().Stamina) {
        if (afValue == 0.0f || afValue > pHigh->fStaminaRegenDelay) {
            float fMax = fStaminaRegenDelayMax.uValue.f;
            pHigh->fStaminaRegenDelay = afValue < fMax ? afValue : fMax;
        }
    } else if (&arInfo == ActorValue::QInstance().ActionPoints) {
        if (afValue == 0.0f || afValue > pHigh->fActionPointsRegenDelay) {
            float fMax = fActionPointsRegenDelayMax.uValue.f;
            pHigh->fActionPointsRegenDelay = afValue < fMax ? afValue : fMax;
        }
    } else if (&arInfo == ActorValue::QInstance().Rads) {
        if (afValue == 0.0f || afValue > pHigh->fRadsRegenDelay) {
            float fMax = fRadsRegenDelayMax.uValue.f;
            pHigh->fRadsRegenDelay = afValue < fMax ? afValue : fMax;
        }
    }
}
}   // namespace ns_AIProcess_SetRegenDelay

// @f4 0x140e47570  game/ai/AIProcess_High.cpp:10109
extern const float real_40490fdb;

struct MotionStep {
  float x, y, z;
  MotionStep operator-(const MotionStep &rhs) const {
    MotionStep v = {x - rhs.x, y - rhs.y, z - rhs.z};
    return v;
  }
  float planarSquared() const { return x * x + y * y; }
  float length() const { return sqrtf(x * x + y * y + z * z); }
};
struct MotionSample {
  MotionStep previous, current;
  float rotationX, heading, headingOffset;
};
struct MotionOutput {
  float speed, heading;
};
struct MotionHistory {
  char state[0x170];
  float stableTime;
};
struct MotionTracker {
  char state[0x10];
  MotionHistory *history;
};

// Minimum speed change and angle change are motion feedback settings.
extern float fMotionFeedbackMinSpeedDelta_uValue_str, fMotionFeedbackMinAngleDelta_uValue_str, DEG_TO_RAD_AIProcess_High;
extern float fMotionFeedbackMinTime_uValue_str, fMotionFeedbackMinSpeed_uValue_str, TWOPI_AIProcess_High;
extern float NiPoint3_GetZAngleFromVector(const MotionStep &);
extern float NiPoint3_GetUnclampedZAngleFromVector(const MotionStep &);

bool AIProcess_ComputeMotionFeedbackSpeedAndDirection(MotionTracker *tracker, const MotionSample &sample, float dt,
                   MotionOutput &out) {
  bool success;
  if (tracker->history && dt > 0.0f) {
    success = true;
    float invTime = 1.0f / dt;
    float speed = sqrtf(sample.current.x * sample.current.x +
                        sample.current.y * sample.current.y) *
                  invTime;
    if (sample.current.x != 0.0f || sample.current.y != 0.0f) {

      float turn =
          NiPoint3_GetZAngleFromVector(sample.current) - sample.headingOffset - sample.heading;
      {
        const float pi = real_40490fdb;
        const float lower = -3.14159265358979323846f;
        const float period = -2.0f * lower;
        if (turn > pi)
          turn = fmodf(turn - lower, period) - pi;
        else if (turn < lower)
          turn = fmodf(turn - lower, period) + pi;
      }
      MotionStep difference = sample.current - sample.previous;
      difference.x *= invTime;
      difference.y *= invTime;
      float headingChange = 0.0f;
      if (sample.current.planarSquared() > 0.1f * 0.1f &&
          sample.previous.planarSquared() > 0.1f * 0.1f) {
        float current = NiPoint3_GetUnclampedZAngleFromVector(sample.current);
        headingChange = current - NiPoint3_GetUnclampedZAngleFromVector(sample.previous);
        {
          const float pi = real_40490fdb;
          const float lower = -3.14159265358979323846f;
          const float period = -2.0f * lower;
          if (headingChange > pi)
            headingChange = fmodf(headingChange - lower, period) - pi;
          else if (headingChange < lower)
            headingChange = fmodf(headingChange - lower, period) + pi;
        }
      }
      difference.y *= difference.y;
      difference.x *= difference.x;
      float speedDeltaSquared = difference.y + difference.x;
      tracker->history->stableTime += dt;
      const float minimumSpeedDelta = fMotionFeedbackMinSpeedDelta_uValue_str;
      const float minimumSpeedDeltaSquared =
          minimumSpeedDelta * minimumSpeedDelta;
      if (speedDeltaSquared > minimumSpeedDeltaSquared ||
          fabsf(headingChange) > DEG_TO_RAD_AIProcess_High * fMotionFeedbackMinAngleDelta_uValue_str)
        tracker->history->stableTime = 0.0f;
      if (tracker->history->stableTime < fMotionFeedbackMinTime_uValue_str) {
        if (speed < fMotionFeedbackMinSpeed_uValue_str) {
          speed = 0.0f;
          turn = 0.0f;
        } else {
          float limit = dt * TWOPI_AIProcess_High;
          float lower = -limit;
          if (turn > limit)
            turn = limit;
          else if (turn < lower)
            turn = lower;
        }
        out.speed = speed;
        out.heading = turn + sample.heading;
      } else {
        out.speed = sample.previous.length() * invTime;
        if (out.speed > fMotionFeedbackMinSpeed_uValue_str) {
          float heading = NiPoint3_GetZAngleFromVector(sample.previous);
          if (heading != FLT_MAX)
            out.heading = heading - sample.headingOffset;
        } else {
          out.heading = sample.heading;
        }
      }
    }
  } else {
    success = false;
  }
  return success;
}

// @f4 0x140e5ebc0  game/ai/AIProcess_High.cpp:15485
namespace ns_AIProcess_ProcessCreateFollow_High {
class BSHandleRefObject : public NiRefObject {
public:
    void ReleaseHandle() {
        long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
        if (!(count & 0x3ff)) DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  void release() {
    if (m_pObject)
      m_pObject->ReleaseHandle();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->ReleaseHandle();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T *);
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefHandle;
typedef BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> RefManager;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > ActorHandle;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern Actor *pPlayer_2;
extern RefHandle hPlayer_2;

template<class T>
inline BSPointerHandle<T, BSUntypedPointerHandle<21,5> > MakeHandle(T *object) {
    if (object && !(object->m_uiRefCount & 0x3ff)) {
        BSPointerHandle<T, BSUntypedPointerHandle<21,5> > invalid;
        invalid.iBits = BSUntypedPointerHandle_21_5_hNull;
        return invalid;
    }
    return BSPointerHandleManagerInterface<T,HandleManager>::CreateHandle(object);
}
class PackageTarget {
public:
    int GetTargValue() const;
};
extern int PackageTarget_GetTargType(PackageTarget const *);
extern TESBoundObject *PackageTarget_GetTargObject(PackageTarget const *);
class TESPackage : public TESForm {
public:
    char packageData[0x20];
    PackageTarget *pPackTarg;
    TESObjectREFR *GetEscortTargetForPackage(Actor *,bool);
};
class ActorPackageData {};
class EscortActorPackageData : public ActorPackageData {
public:
    char packageState[0x20];
    BSSimpleList<ActorHandle> EscortedActors;
    int GetNumEscortedActorsOfType(Actor *,TESBoundObject *);
    void AddEscortedActor(ActorHandle);
};
class MiddleHighProcessData {
public:
    char eventSourceAndPose[0x60];
    ActorPackage RunOncePackage;
};
class MiddleLowProcessData;
class HighProcessData;
class AIProcess {
public:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData *pMiddleHigh;
    HighProcessData* pHigh;
    ActorPackage CurrentPackage;
    char processState[0xbc-0x48];
    RefHandle hTarget;
    ActorPackageData *GetInstanceDataThatIsRunning();
    void SetTarget(Actor *,RefHandle);
    void CreateFollowforEscort(Actor *,TESPackage *);
    void AddToProcedureIndexRunning(Actor *,int);
    void ProcessCreateFollow_High(Actor *);
};
class Calendar;
extern Calendar *BSTSingletonSDMBase_pinstanceS_Calendar;
extern float Calendar_GetHour(Calendar *);
extern TESPackage *AIProcess_GetPackageThatIsRunning_2(AIProcess *);
extern TESPackage *AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(AIProcess *);
extern bool Actor_IsPathingComplete(const Actor *);

// src: PC_PDB_2019 0x140e5ebc0
void AIProcess::ProcessCreateFollow_High(Actor *apActor) {
    TESPackage *package = AIProcess_GetPackageThatIsRunning_2(this);
    if (!package || !package->pPackTarg) return;
    PackageTarget *target = package->pPackTarg;
    int type = PackageTarget_GetTargType(target);
    bool single = type == 0 || type == 3;
    bool byObject = type == 1;
    EscortActorPackageData *data = static_cast<EscortActorPackageData *>(GetInstanceDataThatIsRunning());
    TESBoundObject *object = PackageTarget_GetTargObject(target);
    ActorHandle player = MakeHandle(pPlayer_2);
    BSSimpleList<ActorHandle> *node = &data->EscortedActors;
    while (node && node->m_item.iBits != player.iBits) node = node->m_pkNext;
    bool escortPlayer = node != 0;
    NiPointer<TESObjectREFR> sptarget;
    RefManager::GetSmartPointer(hTarget,sptarget);
    int needed = single ? 1 : target->GetTargValue();
    int count = needed;
    if (byObject) count -= data->GetNumEscortedActorsOfType(apActor,object);
    for (int i=0; i<count; ++i) {
        SetTarget(apActor,MakeHandle(package->GetEscortTargetForPackage(apActor,true)));
        RefManager::GetSmartPointer(hTarget,sptarget);
        TESObjectREFR *ref = sptarget;
        if (!ref) {
            if (!single) break;
            if (escortPlayer) SetTarget(apActor,hPlayer_2);
            Actor_IsPathingComplete(apActor);
            AddToProcedureIndexRunning(apActor,1);
            return;
        }
        Actor *actor = ref->cFormType == 65 ? static_cast<Actor *>(ref) : 0;
        if (actor) {
            if (ref != pPlayer_2) {
                CreateFollowforEscort(apActor,package);
                EscortActorPackageData *running = static_cast<EscortActorPackageData *>(GetInstanceDataThatIsRunning());
                ActorHandle hescortedActor = MakeHandle(ref->cFormType == 65 ? static_cast<Actor *>(ref) : 0);
                running->AddEscortedActor(hescortedActor);
            } else { escortPlayer = true; --needed; }
        }
    }
    if (escortPlayer) SetTarget(apActor,hPlayer_2);
    RefManager::GetSmartPointer(hTarget,sptarget);
    if (needed > 0) needed -= data->GetNumEscortedActorsOfType(apActor,object);
    float start = (AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(this) ? pMiddleHigh->RunOncePackage : CurrentPackage).fPackageStartTime;
    if (fabsf(Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar)-start) >= 0.15f || (sptarget && needed<=0))
        AddToProcedureIndexRunning(apActor,1);
    sptarget.release();
}
}   // namespace ns_AIProcess_ProcessCreateFollow_High

// @f4 0x140e62470  game/ai/AIProcess_High.cpp:531
extern "C" float BSRandom_Float0To1();
extern "C" void NiPoint3_Unitize(void* self);

struct Vec3 {
    float x;
    float y;
    float z;
};

extern "C" Vec3* ComputeRandomPoint(Vec3* self, const Vec3* other, float a, float b, uint8_t flag)
{
    float x = BSRandom_Float0To1();
    float y = BSRandom_Float0To1();
    float z = 0.0f;
    if (flag != 0) {
        z = BSRandom_Float0To1();
    }
    self->x = x;
    self->y = y;
    self->z = z;
    NiPoint3_Unitize(self);
    float r = BSRandom_Float0To1();
    float sum = b + a;
    float s = r * sum;
    if (s < b) {
        s = b;
    }
    float sz = s * self->z + other->z;
    float sx = s * self->x + other->x;
    float sy = s * self->y + other->y;
    self->z = sz;
    self->x = sx;
    self->y = sy;
    return self;
}

// @f4 0x140e626f0  game/ai/AIProcess_High.cpp:609
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" float TESRace_GetChatterMinValue(void* self);
extern "C" float TESRace_GetChatterMaxValue(void* self);
extern "C" void BSRandom_Float(float min, float max);

struct Cls {
    uint8_t unk00[0x58];
    uint8_t unk58[0x3c0];
    void* unk_418;
};

struct Race {
    uint8_t unk00[0x184];
    float unk_184;
};

extern "C" void CalcRandomIdleChatterTime(Cls* self)
{
    void* a = BSTSingletonImplicit_ActorValue_QInstance();
    void* rdi = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0xe8);
    void* b = BSTSingletonImplicit_ActorValue_QInstance();
    void* rbp = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0xf0);

    void** vtbl = *reinterpret_cast<void***>(self->unk58);
    float xmm7 = reinterpret_cast<float(*)(void*, void*)>(vtbl[1])(self->unk58, rdi);

    void** vtbl2 = *reinterpret_cast<void***>(self->unk58);
    float xmm6 = reinterpret_cast<float(*)(void*, void*)>(vtbl2[1])(self->unk58, rbp);

    __m128 zero = _mm_setzero_ps();

    if (xmm7 == reinterpret_cast<Race*>(rdi)->unk_184) {
        float v = TESRace_GetChatterMinValue(self->unk_418);
        if (v != _mm_cvtss_f32(zero)) {
            xmm7 = v;
        }
    }

    if (xmm6 == reinterpret_cast<Race*>(rbp)->unk_184) {
        float v = TESRace_GetChatterMaxValue(self->unk_418);
        if (v != _mm_cvtss_f32(zero)) {
            xmm6 = v;
        }
    }

    BSRandom_Float(xmm7, xmm6);
}

// @f4 0x140e64460  game/ai/AIProcess_High.cpp:9215
namespace ns_CheckShouldHelp {
// src: PC_PDB_2019 0x140e64460 (`anonymous namespace'::CheckShouldHelp, Game/AI/AIProcess_High.cpp)

class Actor;


class AITimeStamp
{
public:
    float fTime;
};

class AIProcess
{
public:
    AITimeStamp GetDeathTimeStamp() const;
};


class CombatManager
{
public:
    bool GetWanttoHelpGroup(Actor* apHelper, Actor* apTarget);
};

class TESObjectREFR
{
public:
    virtual void VirtualSlot000();
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void VirtualSlot178();
    virtual void VirtualSlot179();
    virtual void VirtualSlot180();
    virtual void VirtualSlot181();
    virtual void VirtualSlot182();
    virtual void VirtualSlot183();
    virtual void VirtualSlot184();
    virtual void VirtualSlot185();
    virtual void VirtualSlot186();
    virtual void VirtualSlot187();
    virtual void VirtualSlot188();
    virtual void VirtualSlot189();
    virtual void VirtualSlot190();
    virtual void VirtualSlot191();
    virtual bool IsDead(bool abNotEssential) const;   // slot 192, src: vtable + shared symbol map
    virtual void VirtualSlot193();
    virtual void VirtualSlot194();
    virtual void VirtualSlot195();
    virtual void VirtualSlot196();
    virtual void VirtualSlot197();
    virtual void VirtualSlot198();
    virtual void VirtualSlot199();
    virtual void VirtualSlot200();
    virtual void VirtualSlot201();
    virtual void VirtualSlot202();
    virtual void VirtualSlot203();
    virtual void VirtualSlot204();
    virtual void VirtualSlot205();
    virtual void VirtualSlot206();
    virtual void VirtualSlot207();
    virtual void VirtualSlot208();
    virtual void VirtualSlot209();
    virtual void VirtualSlot210();
    virtual void VirtualSlot211();
    virtual void VirtualSlot212();
    virtual void VirtualSlot213();
    virtual void VirtualSlot214();
    virtual void VirtualSlot215();
    virtual void VirtualSlot216();
    virtual void VirtualSlot217();
    virtual void VirtualSlot218();
    virtual void VirtualSlot219();
    virtual void VirtualSlot220();
    virtual void VirtualSlot221();
    virtual void VirtualSlot222();
    virtual void VirtualSlot223();
    virtual void VirtualSlot224();
    virtual void VirtualSlot225();
    virtual void VirtualSlot226();
    virtual void VirtualSlot227();
    virtual void VirtualSlot228();
    virtual void VirtualSlot229();
    virtual void VirtualSlot230();
    virtual void VirtualSlot231();
    virtual void VirtualSlot232();
    virtual void VirtualSlot233();
    virtual void VirtualSlot234();
    virtual void VirtualSlot235();
    virtual void VirtualSlot236();
    virtual void VirtualSlot237();
    virtual void VirtualSlot238();
    virtual void VirtualSlot239();
    virtual void VirtualSlot240();
    virtual void VirtualSlot241();
    virtual CombatGroup* GetCombatGroup() const;       // slot 242, reads pCombatController->pCombatGroup
    virtual void VirtualSlot243();
    virtual void VirtualSlot244();
    virtual void VirtualSlot245();
    virtual void VirtualSlot246();
    virtual void VirtualSlot247();
    virtual void VirtualSlot248();
    virtual void VirtualSlot249();
    virtual void VirtualSlot250();
    virtual void VirtualSlot251();
    virtual void VirtualSlot252();
    virtual void VirtualSlot253();
    virtual bool IsInCombat() const;                   // slot 254, reasoned: combat controller present and active

    BGSWorldLocation GetWorldLocation() const;
};

// src: PC_PDB_2019 (Actor, reduced to the fields this function reads)
class Actor : public TESObjectREFR
{
public:
    bool IsAlarmed();
    bool IsInCombatantFaction() const;
    bool AreCombatTargetsInCombatantFaction() const;
    bool GetShouldHelp(Actor* apTarget);

    char pad[0x300 - 8];
    AIProcess* pCurrentProcess;            // 0x300
    char pad2[0x384 - 0x308];
    unsigned int hMyKiller;                // 0x384
};

extern CombatManager* BSTSingletonSDMBase_pinstanceS_CombatManager;   // CombatManager::pinstanceS
extern float AITimer_fTimer;            // current game time

namespace
{
    bool CheckShouldHelp(Actor* apOwner, Actor* apTarget)
    {
        bool bShouldHelp = false;
        if (apTarget->IsInCombat() && !apTarget->IsDead(false) && !apOwner->IsAlarmed()
            && (apOwner->IsInCombatantFaction() || !apTarget->IsInCombatantFaction()
                || !apTarget->AreCombatTargetsInCombatantFaction()))
        {
            if (apTarget->GetCombatGroup())
            {
                if (apOwner->GetCombatGroup() != apTarget->GetCombatGroup()
                    && apTarget->GetCombatGroup()->FindTargetNearLocation(apTarget->GetWorldLocation(), 8192.0f, false))
                {
                    bShouldHelp = BSTSingletonSDMBase_pinstanceS_CombatManager->GetWanttoHelpGroup(apOwner, apTarget);
                }
            }
        }
        else if (apTarget->pCurrentProcess
            && AITimer_fTimer - apTarget->pCurrentProcess->GetDeathTimeStamp().fTime < 5.0f
            && apTarget->hMyKiller)
        {
            if (apOwner->GetShouldHelp(apTarget))
                bShouldHelp = true;
        }
        return bShouldHelp;
    }
}
}   // namespace ns_CheckShouldHelp

// @f4 0x140e646c0  game/ai/AIProcess_High.cpp:9247
namespace ns_CheckShouldAvoid {
class ActorValueInfo;

// Only the members this function needs. The layouts follow the PC_PDB_2019 base lists; names marked
// "guess" are reasoned. Virtual slots named SlotXX are not called here and were not identified.


// The ActorValue singleton holds one ActorValueInfo pointer per actor value.
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    ActorValueInfo* pUnknown00;   // +00 meaning unknown
    ActorValueInfo* pUnknown08;   // +08 meaning unknown
    ActorValueInfo* pAggression;  // +10 registered as "Aggression" (RegisterActorValues)
    ActorValueInfo* pUnknown18;   // +18 meaning unknown
    ActorValueInfo* pUnknown20;   // +20 meaning unknown
    ActorValueInfo* pUnknown28;   // +28 meaning unknown
    ActorValueInfo* pUnknown30;   // +30 meaning unknown
    ActorValueInfo* pUnknown38;   // +38 meaning unknown
    ActorValueInfo* pUnknown40;   // +40 meaning unknown
    ActorValueInfo* pUnknown48;   // +48 meaning unknown
    ActorValueInfo* pUnknown50;   // +50 meaning unknown
    ActorValueInfo* pUnknown58;   // +58 meaning unknown
    ActorValueInfo* pUnknown60;   // +60 meaning unknown
    ActorValueInfo* pUnknown68;   // +68 meaning unknown
    ActorValueInfo* pUnknown70;   // +70 meaning unknown
    ActorValueInfo* pUnknown78;   // +78 meaning unknown
    ActorValueInfo* pUnknown80;   // +80 meaning unknown
    ActorValueInfo* pUnknown88;   // +88 meaning unknown
    ActorValueInfo* pUnknown90;   // +90 meaning unknown
    ActorValueInfo* pConfidence;  // +98 registered as "Confidence" (RegisterActorValues)
};

class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    TESFileArray* pSourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short usInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};





class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;  // parameter name is a guess
};



class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class TESBoundObject;
class BGSInventoryList;

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04(); virtual void Slot05(); virtual void Slot06();
    virtual void Slot07(); virtual void Slot08(); virtual void Slot09(); virtual void Slot0A(); virtual void Slot0B(); virtual void Slot0C();
    virtual void Slot0D(); virtual void Slot0E(); virtual void Slot0F(); virtual void Slot10(); virtual void Slot11(); virtual void Slot12();
    virtual void Slot13(); virtual void Slot14(); virtual void Slot15(); virtual void Slot16(); virtual void Slot17(); virtual void Slot18();
    virtual void Slot19(); virtual void Slot1A(); virtual void Slot1B(); virtual void Slot1C(); virtual void Slot1D(); virtual void Slot1E();
    virtual void Slot1F(); virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23(); virtual void Slot24();
    virtual void Slot25(); virtual void Slot26(); virtual void Slot27(); virtual void Slot28(); virtual void Slot29(); virtual void Slot2A();
    virtual void Slot2B(); virtual void Slot2C(); virtual void Slot2D(); virtual void Slot2E(); virtual void Slot2F(); virtual void Slot30();
    virtual void Slot31(); virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35(); virtual void Slot36();
    virtual void Slot37(); virtual void Slot38(); virtual void Slot39(); virtual void Slot3A(); virtual void Slot3B(); virtual void Slot3C();
    virtual void Slot3D(); virtual void Slot3E(); virtual void Slot3F(); virtual void Slot40(); virtual void Slot41(); virtual void Slot42();
    virtual void Slot43(); virtual void Slot44(); virtual void Slot45(); virtual void Slot46(); virtual void Slot47(); virtual void Slot48();
    virtual void Slot49(); virtual void Slot4A(); virtual void Slot4B(); virtual void Slot4C(); virtual void Slot4D(); virtual void Slot4E();
    virtual void Slot4F(); virtual void Slot50(); virtual void Slot51(); virtual void Slot52(); virtual void Slot53(); virtual void Slot54();
    virtual void Slot55(); virtual void Slot56(); virtual void Slot57(); virtual void Slot58(); virtual void Slot59(); virtual void Slot5A();
    virtual void Slot5B(); virtual void Slot5C(); virtual void Slot5D(); virtual void Slot5E(); virtual void Slot5F(); virtual void Slot60();
    virtual void Slot61(); virtual void Slot62(); virtual void Slot63(); virtual void Slot64(); virtual void Slot65(); virtual void Slot66();
    virtual void Slot67(); virtual void Slot68(); virtual void Slot69(); virtual void Slot6A(); virtual void Slot6B(); virtual void Slot6C();
    virtual void Slot6D(); virtual void Slot6E(); virtual void Slot6F(); virtual void Slot70(); virtual void Slot71(); virtual void Slot72();
    virtual void Slot73(); virtual void Slot74(); virtual void Slot75(); virtual void Slot76(); virtual void Slot77(); virtual void Slot78();
    virtual void Slot79(); virtual void Slot7A(); virtual void Slot7B(); virtual void Slot7C(); virtual void Slot7D(); virtual void Slot7E();
    virtual void Slot7F(); virtual void Slot80(); virtual void Slot81(); virtual void Slot82(); virtual void Slot83(); virtual void Slot84();
    virtual void Slot85(); virtual void Slot86(); virtual void Slot87(); virtual void Slot88(); virtual void Slot89(); virtual void Slot8A();
    virtual void Slot8B(); virtual void Slot8C(); virtual void Slot8D(); virtual void Slot8E(); virtual void Slot8F(); virtual void Slot90();
    virtual void Slot91(); virtual void Slot92(); virtual void Slot93(); virtual void Slot94(); virtual void Slot95(); virtual void Slot96();
    virtual void Slot97(); virtual void Slot98(); virtual void Slot99(); virtual void Slot9A(); virtual void Slot9B(); virtual void Slot9C();
    virtual void Slot9D(); virtual void Slot9E(); virtual void Slot9F(); virtual void SlotA0(); virtual void SlotA1(); virtual void SlotA2();
    virtual void SlotA3(); virtual void SlotA4(); virtual void SlotA5(); virtual void SlotA6(); virtual void SlotA7(); virtual void SlotA8();
    virtual void SlotA9(); virtual void SlotAA(); virtual void SlotAB(); virtual void SlotAC(); virtual void SlotAD(); virtual void SlotAE();
    virtual void SlotAF(); virtual void SlotB0(); virtual void SlotB1(); virtual void SlotB2(); virtual void SlotB3(); virtual void SlotB4();
    virtual void SlotB5(); virtual void SlotB6(); virtual void SlotB7(); virtual void SlotB8(); virtual void SlotB9(); virtual void SlotBA();
    virtual void SlotBB(); virtual void SlotBC(); virtual void SlotBD(); virtual void SlotBE(); virtual void SlotBF();
    virtual bool IsDead(bool abNotEssential) const;  // slot C0, parameter name is a guess

    TESObjectCELL* pParentCell;          // +B8
    OBJ_REFR data;                       // +C0
    LOADED_REF_DATA* pLoadedData;        // +F0
    BGSInventoryList* pInventoryList;    // +F8
    ExtraDataList* pExtraList;           // +100 guess: a smart pointer in the original
    unsigned short usRefScale;           // +108
    unsigned char eModelState;           // +10A
    bool bPredestroyed;                  // +10B
};


class ActorState
{
public:
    virtual ~ActorState();

    unsigned int uiFlags01;  // +08 guess; bits 17-20 hold the life state
    unsigned int uiFlags02;  // +0C guess
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    virtual void SlotC1(); virtual void SlotC2(); virtual void SlotC3(); virtual void SlotC4(); virtual void SlotC5(); virtual void SlotC6();
    virtual void SlotC7(); virtual void SlotC8(); virtual void SlotC9(); virtual void SlotCA(); virtual void SlotCB(); virtual void SlotCC();
    virtual void SlotCD(); virtual void SlotCE(); virtual void SlotCF(); virtual void SlotD0(); virtual void SlotD1(); virtual void SlotD2();
    virtual void SlotD3(); virtual void SlotD4(); virtual void SlotD5(); virtual void SlotD6(); virtual void SlotD7(); virtual void SlotD8();
    virtual void SlotD9(); virtual void SlotDA(); virtual void SlotDB(); virtual void SlotDC(); virtual void SlotDD(); virtual void SlotDE();
    virtual void SlotDF(); virtual void SlotE0(); virtual void SlotE1(); virtual void SlotE2(); virtual void SlotE3(); virtual void SlotE4();
    virtual void SlotE5(); virtual void SlotE6(); virtual void SlotE7(); virtual void SlotE8(); virtual void SlotE9(); virtual void SlotEA();
    virtual void SlotEB(); virtual void SlotEC(); virtual void SlotED(); virtual void SlotEE(); virtual void SlotEF(); virtual void SlotF0();
    virtual void SlotF1(); virtual void SlotF2(); virtual void SlotF3(); virtual void SlotF4(); virtual void SlotF5(); virtual void SlotF6();
    virtual void SlotF7(); virtual void SlotF8(); virtual void SlotF9(); virtual void SlotFA(); virtual void SlotFB(); virtual void SlotFC();
    virtual void SlotFD();
    virtual bool IsInCombat() const;  // slot FE, guess: true when the actor has an active combat controller
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;  // ActorValueOwner override

    bool GetShouldAttackActor(Actor* apTarget, char acValue);  // parameter names are guesses
    float CalculateCombatStrength(Actor* apOpponent);          // parameter name is a guess
};

class TESAIForm
{
public:
    static float GetConfidenceLevel(unsigned char aeLevel);  // decorated name takes unsigned char; parameter name is a guess
};

namespace
{

// src: PC_PDB_2019 0x140e646c0
bool CheckShouldAvoid(Actor* apOwner, Actor* apTarget)
{
    bool bShouldAvoid = false;
    if (!apOwner->IsInCombat() && !apTarget->IsDead(false)) {
        unsigned int uiLifeState = (apTarget->uiFlags01 >> 17) & 0xF;
        if (uiLifeState != 3 && uiLifeState != 6) {  // guess: 3 = unconscious, 6 = restrained
            const ActorValueInfo* pAggressionInfo = ActorValue::QInstance().pAggression;
            if (apOwner->GetActorValue(*pAggressionInfo) <= 0.0f
                && apTarget->GetShouldAttackActor(apOwner, -1)) {
                float fOwnerStrength = apOwner->CalculateCombatStrength(apTarget);
                float fTargetStrength = apTarget->CalculateCombatStrength(apOwner);
                if (fTargetStrength == 0.0f)
                    fTargetStrength = 1.0f;
                const ActorValueInfo* pConfidenceInfo = ActorValue::QInstance().pConfidence;
                float fConfidence = apOwner->GetActorValue(*pConfidenceInfo);
                if (fOwnerStrength / fTargetStrength < TESAIForm::GetConfidenceLevel((unsigned char)fConfidence))
                    bShouldAvoid = true;
            }
        }
    }
    return bShouldAvoid;
}

}
}   // namespace ns_CheckShouldAvoid

// @f4 0x140e64e70  game/ai/AIProcess_High.cpp:9605
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

class BGSAttractionRule;


// src: PC_PDB_2019 (BGSAttractionRule: nested ATTRACTION_RULE_DATA at +0x20)
class BGSAttractionRule : public TESForm
{
public:
    struct ATTRACTION_RULE_DATA
    {
        float fRadius;       // 0x00
        float fMinDelay;     // 0x04
        float fMaxDelay;     // 0x08
        bool bRequiresLOS;   // 0x0c
        bool bCombatTarget;  // 0x0d
    };

    ATTRACTION_RULE_DATA Data;   // 0x20
};


// TESObjectREFR methods not yet declared in TESObjectREFR.h:
// CheckKeywordAttraction (0x1403f72a0), GetDistanceSqFromReference (0x14040f6f0), GetHandle (0x140411410).
const BGSKeyword* TESObjectREFR_CheckKeywordAttraction(const TESObjectREFR* apThis, const TESObjectREFR& arRef);
float TESObjectREFR_GetDistanceSqFromReference(const TESObjectREFR* apThis, const TESObjectREFR* apRef, bool abUse3DMax, bool abUseZ, bool abRelativeToOwner);
BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& TESObjectREFR_GetHandle(
    TESObjectREFR* apThis,
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arOut);

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);

    template <class T>
    unsigned int CRC64(const T& aData, unsigned int aInitialValue)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }
}

struct KeywordDelayEntry
{
    const BGSKeyword* Key;              // 0x00
    AITimeStamp Value;                  // 0x08
    KeywordDelayEntry* pNext; // 0x10
};

struct KeywordDelayHashMap
{
    const KeywordDelayEntry* FindEntry(unsigned int auiHashValue, const BGSKeyword* const& aKey) const
    {
        const KeywordDelayEntry* pFound = 0;
        if (pTable)
        {
            const KeywordDelayEntry* pEntry = &pTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    bool GetAt(const BGSKeyword* const& aKey, AITimeStamp& aValue) const
    {
        const KeywordDelayEntry* pEntry = FindEntry(BSCRC32::CRC64(aKey, 0), aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->Value;
        return bFound;
    }

    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    unsigned int uiSize;                      // 0x0c
    unsigned int uiFree;                      // 0x10
    unsigned int uiLastFree;                  // 0x14
    KeywordDelayEntry* pTerminator; // 0x18
    uint64_t unk20;                           // 0x20
    KeywordDelayEntry* pTable;      // 0x28
};

extern KeywordDelayHashMap AttractionKeywordDelayMap;
extern float AITimer_fTimer;
extern SettingT<GameSettingCollection> fDistanceforAttractionObject;
extern AttractionObjectLOSManager* BSTSingletonSDMBase_pinstanceS_AttractionObjectLOSManager;

namespace
{
    // src: PC_PDB_2019 (struct AttractData in Game/AI/AIProcess_High.cpp)
    struct AttractData
    {
        AttractData(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, const BGSKeyword* apKeyword)
            : hRef(ahRef), pKeyword(apKeyword)
        {
        }

        AttractData(AttractData&& aOther)
            : hRef(aOther.hRef), pKeyword(aOther.pKeyword)
        {
        }

        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;   // 0x00
        const BGSKeyword* pKeyword;                                             // 0x08
    };
}

// src: PC_PDB_2019 (BSScrapArray<T> over shared BSTArray<T, BSScrapArrayAllocator>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(T&& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        new (&(*this)[uiIndex]) T(std::move(arItem));
        return uiIndex;
    }
};

// src: PC_PDB_2019 (closure of lambda_ce48759b82db5b174c4cf4cb276f15a1 in AIProcess::UpdateDetection)
class lambda_ce48759b82db5b174c4cf4cb276f15a1
{
public:
    lambda_ce48759b82db5b174c4cf4cb276f15a1(Actor*& _ApOwner, BSScrapArray<AttractData>& _AttractObjects)
        : apOwner(_ApOwner), attractObjects(_AttractObjects)
    {
    }

    BSContainer::ForEachResult operator()(TESObjectREFR& arRef) const;

    Actor*& apOwner;                            // 0x00
    BSScrapArray<AttractData>& attractObjects;  // 0x08
};

static inline bool TestFlagBit(unsigned int auiFlags, unsigned int auiBit)
{
    return ((auiFlags >> auiBit) & 1) != 0;
}

static inline bool GetDisabledOrDeleted(const TESForm& arForm)
{
    return TestFlagBit(arForm.iFormFlags, 11) || TestFlagBit(arForm.iFormFlags, 5);
}

static inline bool HasAttractionKeywordFlag(const TESForm& arForm)
{
    return TestFlagBit(arForm.sInGameFormFlags, 5);
}

// src: PC_PDB_2019 0x140e64e70
BSContainer::ForEachResult lambda_ce48759b82db5b174c4cf4cb276f15a1::operator()(TESObjectREFR& arRef) const
{
    if (&arRef != apOwner && !GetDisabledOrDeleted(arRef) && HasAttractionKeywordFlag(arRef))
    {
        const BGSKeyword* pKeyword = TESObjectREFR_CheckKeywordAttraction(&arRef, *apOwner);
        if (pKeyword)
        {
            BGSAttractionRule* pRule = BGSKeyword::GetAttractionRuleForKeyword(pKeyword);
            if (!pRule || !pRule->Data.bCombatTarget)
            {
                AITimeStamp delay;
                if (!AttractionKeywordDelayMap.GetAt(pKeyword, delay) || (delay.fTimeStamp - AITimer_fTimer) <= 0.0f)
                {
                    const float fRadius = pRule ? pRule->Data.fRadius : fDistanceforAttractionObject.uValue.f;
                    if (TESObjectREFR_GetDistanceSqFromReference(&arRef, apOwner, false, false, true) <= fRadius * fRadius)
                    {
                        if (!pRule || !pRule->Data.bRequiresLOS ||
                            BSTSingletonSDMBase_pinstanceS_AttractionObjectLOSManager->CalculateAttractionObjectLOS(apOwner, &arRef, -1.0f))
                        {
                            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
                            attractObjects.Add(AttractData(TESObjectREFR_GetHandle(&arRef, hRef), pKeyword));
                        }
                    }
                }
            }
        }
    }
    return BSContainer::Continue;
}

// @f4 0x140e65170  game/ai/AIProcess_High.cpp:13020
// A projectile in flight; layout stand-in exposing only the shooter handle at +0x1A8.
class Projectile : public TESObjectREFR
{
public:
    void* ImpactsA_pBuffer;   // 0x110
    void* unk118;   // 0x118
    void* unk120;   // 0x120
    void* unk128;   // 0x128
    void* unk130;   // 0x130
    void* unk138;   // 0x138
    void* unk140;   // 0x140
    void* unk148;   // 0x148
    void* unk150;   // 0x150
    void* unk158;   // 0x158
    void* unk160;   // 0x160
    void* unk168;   // 0x168
    bhkNPCollisionObject* spCollisionObject_m_pObject;   // 0x170
    TESObjectREFR* spDroppedRefr_m_pObject;   // 0x178
    void* unk180;   // 0x180
    void* unk188;   // 0x188
    void* unk190;   // 0x190
    NiLight* spLight_m_pObject;   // 0x198
    void* spActorCause_m_pObject;   // 0x1a0
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hShooter;   // 0x1a8
};

enum DETECTION_TYPE
{
    DETECTION_TYPE_SOUND = 2
};

class CombatUtilities
{
public:
    static void CalculateClosestProjectileLocation(const Projectile& arProjectile, const NiPoint3& arPoint, float afSpeed, NiPoint3& arLocation);
};

extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hPlayer_2;   // player actor handle
extern Actor* pPlayer_2;                                                   // player actor
extern float fAggroRadiusViolatedCheckProjectileTime_uValue_str;                                                    // aggro projectile lookahead time

void Actor_ForceDetectEvent(Actor* apThis, Actor& arTarget, DETECTION_TYPE aeType, NiPoint3& arLocation);

// src: PC_PDB_2019 0x140e65170
class lambda_53ba5a99b26e1012ca675fe7277392a1
{
public:
    Actor** ppTarget;     // 0x00
    float* pfRadius;      // 0x08
    bool* pbDetected;     // 0x10

    bool operator()(Projectile* const& aspProjectile) const;
};

// src: PC_PDB_2019 0x140e65170
bool lambda_53ba5a99b26e1012ca675fe7277392a1::operator()(Projectile* const& aspProjectile) const
{
    if (aspProjectile && aspProjectile->hShooter == hPlayer_2)
    {
        NiPoint3 projectileLocation;
        CombatUtilities::CalculateClosestProjectileLocation(*aspProjectile, (*ppTarget)->data.Location, fAggroRadiusViolatedCheckProjectileTime_uValue_str, projectileLocation);

        // Q14: 3-axis loop over the point components reproduces the original unrolled squared-distance register allocation.
        const float* pProj = &projectileLocation.x;
        const float* pActor = &(*ppTarget)->data.Location.x;
        float fDistSq = 0.0f;
        for (int i = 0; i < 3; ++i)
        {
            const float fDelta = pProj[i] - pActor[i];
            fDistSq += fDelta * fDelta;
        }

        if (fDistSq < (*pfRadius) * (*pfRadius))
        {
            Actor_ForceDetectEvent(*ppTarget, *pPlayer_2, DETECTION_TYPE_SOUND, projectileLocation);
            *pbDetected = true;
        }
    }
    return !*pbDetected;
}

// @f4 0x140e668d0  bscore/bstarrayalg.h:197
namespace ns_Find_AnimationStateAdjustment {
namespace AnimationSpeedInformationTypes {
    struct AnimationStateAdjustment {
        const char* state;
        union { float speed; unsigned index; } adjustment;
        bool useSpeed;
        bool relative;

        bool operator==(const AnimationStateAdjustment& rhs) const {
            return state == rhs.state && relative == rhs.relative && useSpeed == rhs.useSpeed &&
                (useSpeed ? adjustment.speed == rhs.adjustment.speed : adjustment.index == rhs.adjustment.index);
        }
    };
}


template<class T, class F, class A, class U>
unsigned Find(const BSTArray<T,A>&, const U&, unsigned, const F&);

typedef AnimationSpeedInformationTypes::AnimationStateAdjustment Adjustment;
typedef ArrayEqualFunctor<Adjustment, Adjustment> Equal;
template<>
// src: PC_PDB_2019 0x140e668d0
unsigned Find<Adjustment, Equal, BSTArrayHeapAllocator, Adjustment>(
    const BSTArray<Adjustment, BSTArrayHeapAllocator>& arArray, const Adjustment& arValue,
    unsigned aiStartIndex, const Equal& arFunctor)
{
    unsigned found = -1;
    unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == -1; ++i) {
        if (arFunctor(static_cast<const Adjustment*>(arArray.data)[i], arValue))
            found = i;
    }
    return found;
}
}   // namespace ns_Find_AnimationStateAdjustment

// @f4 0x140e681e0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_AnimationSpeedInformationTypes {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    bool operator==(const BSFixedString& arRHS) const { return pData == arRHS.pData; }

    const char* pData;    // 00
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return this->size; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

namespace AnimationSpeedInformationTypes
{
    // src: PC_PDB_2019 (AnimationSpeedInformationTypes::AnimationStateAdjustment)
    struct AnimationStateAdjustment
    {
        union Variable
        {
            float fValue;
            int iValue;
        };

        bool operator==(const AnimationStateAdjustment& arRHS) const
        {
            return AdjustmentName == arRHS.AdjustmentName && bIsVariable == arRHS.bIsVariable && bUseFloat == arRHS.bUseFloat
                && (bUseFloat ? AdjustmentVariable.fValue == arRHS.AdjustmentVariable.fValue : AdjustmentVariable.iValue == arRHS.AdjustmentVariable.iValue);
        }

        BSFixedString AdjustmentName;   // 00
        Variable AdjustmentVariable;    // 08
        bool bUseFloat;                 // 0c
        bool bIsVariable;               // 0d
    };
}

// src: PC_PDB_2019 0x140e681e0
template <class T, class Allocator, class V>
bool IsInArray(const BSTArray<T, Allocator>& arArray, const V& arValue)
{
    int iIndex = -1;
    for (uint32_t i = 0; i < arArray.GetSize() && iIndex == -1; ++i)
    {
        if (arArray[i] == arValue)
            iIndex = i;
    }
    return iIndex != -1;
}

template bool IsInArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator, AnimationSpeedInformationTypes::AnimationStateAdjustment>(
    const BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator>& arArray,
    const AnimationSpeedInformationTypes::AnimationStateAdjustment& arValue);
}   // namespace ns_IsInArray_AnimationSpeedInformationTypes
