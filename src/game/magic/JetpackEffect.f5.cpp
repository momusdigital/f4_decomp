// Functions of game/magic/JetpackEffect in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_JetpackEffect
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"
#include "TESForm.h"
#include "shared/BSISoundDescriptor.h"
#include "NiAVObject.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BSAudioManager.h"
#include "types/BGSAction.h"
#include "types/hknpCharacterState.h"
extern "C" const __declspec(align(16)) int hkVector4fComparison_maskToComparison_JetpackEffect[64];

// @f4 0x140c60aa0  game/magic/JetpackEffect.cpp:202
#pragma push_macro("HK_MASKTOCMP_F")
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_JetpackEffect

extern void BSFixedString_ctor(BSFixedString*);
extern void BSFixedString_dtor(BSFixedString*);
class Actor;
class TESObjectREFR;

class ActionInput {
public:
    enum ACTIONPRIORITY { Normal = 2 };
    struct Data {
        union {
            float f;
            unsigned u;
        };
        Data(float value) : f(value) {}
    };

protected:
    ActionInput(ACTIONPRIORITY, TESObjectREFR*, BGSAction*, TESObjectREFR*, Data);

public:
    virtual ~ActionInput();
    virtual void* GetSourceContext() const;
    virtual void* GetTargetContext() const;
    virtual void* GetSourceObject() const;
    TESObjectREFR* spRef;
    TESObjectREFR* spTargetRef;
    BGSAction* pAction;
    unsigned ePriority;
    Data ActionData;
};
class TESIdleForm;
class ActionOutput {
public:
    BSFixedString AnimEvent, TargetAnimEvent;
    unsigned iResult;
    TESIdleForm* pSequence;
    const TESIdleForm* pAnimObjIdle;
    unsigned uiSequenceIndex;
    ActionOutput() {
        BSFixedString_ctor(&AnimEvent);
        BSFixedString_ctor(&TargetAnimEvent);
        iResult = 0;
        pSequence = 0;
        pAnimObjIdle = 0;
        uiSequenceIndex = 0;
    }
    ~ActionOutput() {
        BSFixedString_dtor(&TargetAnimEvent);
        BSFixedString_dtor(&AnimEvent);
    }
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
    virtual ~BGSActionData() {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();
    unsigned uiFlags;
    BGSActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target, Data data)
        : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
    virtual void* GetSourceContext() const;
    virtual void* GetTargetContext() const;
    virtual void* GetSourceObject() const;
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();
    TESActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target, Data data)
        : BGSActionData(priority, source, action, target, data) {}
};

extern bool BSSoundHandle_Stop(BSSoundHandle* self);
extern BSSoundHandle BSSoundHandle_NullHandle;

class ValueModifierEffect {
public:
    char pad000[0xa8];

protected:
    Actor* GetTarget();
};
class BSInputEventSingleUser {
public:
    char pad[0x20];
};
class MenuModeChangeEvent;
template <class T>
class BSTEventSink {
public:
    void* vtbl;
};

class JetpackEffect : public ValueModifierEffect, public BSInputEventSingleUser, public BSTEventSink<MenuModeChangeEvent> {
public:
    float fVelocityModAccumulated;
    float fJetpackActiveTime;
    bool bJetpackThrustActive;
    BSSoundHandle JetpackThrustSound;

    void JetpackStart();
};

class bhkCharacterController {
public:
    char characterState[0x160];
    hkVector4f OutVelocity;
    char motionState[0x190];
    unsigned iFlags;
    int eWantState;
};
struct ReferenceVTable {
    void* precedingMethods[139];
    NiAVObject* (*Get3D)(Actor*, bool);
    NiAVObject* (*GetCurrent3D)(Actor*);
};
class TESObjectREFR {
public:
    ReferenceVTable* methods;
    char referenceFields[0xb8];
    struct { float Angle[4]; NiPoint3 Location; } data;
};
class Actor : public TESObjectREFR {
public:
    bhkCharacterController* GetCharController() const;
    bool IsFalling();
};
namespace JetpackUtils {
    BGSSoundDescriptorForm* GetJetpackThrustSound();
}
extern BGSAction* JetpackUtils_GetActionJetpack();
extern bool BSSoundHandle_IsPlaying(BSSoundHandle const*);
extern BSAudioManager& BSAudioManager_QInstance();
extern bool BSAudioManager_GetSoundHandle(BSAudioManager*, BSSoundHandle&, BSISoundDescriptor const&, float, unsigned, void*);
extern void BSSoundHandle_SetObjectToFollow(BSSoundHandle*, NiAVObject*);
extern bool BSSoundHandle_Play(BSSoundHandle*);
extern float fHk2BSScaleSC_JetpackEffect;
extern bool bJetpackInitialThrustOnlyOnTakeoff_uValue_str;

// src: PC_PDB_2019 0x140c60aa0
void JetpackEffect::JetpackStart()
{
    Actor* target = GetTarget();
    if (!target) return;
    bhkCharacterController* controller = target->GetCharController();
    if (!controller) return;
    if (target->IsFalling()) {
        fVelocityModAccumulated = controller->OutVelocity.getComponent(2).getReal() * fHk2BSScaleSC_JetpackEffect;
    } else if (fJetpackActiveTime == 0.0f) {
        fVelocityModAccumulated = 0.0f;
    }
    BGSAction* action = JetpackUtils_GetActionJetpack();
    TESActionData actionData(ActionInput::Normal, target, action, 0, ActionInput::Data(0));
    actionData.DoIt();
    controller->iFlags |= 0x8000;
    controller->eWantState = hknpCharacterState::HK_CHARACTER_USER_STATE_1;
    if (BSSoundHandle_IsPlaying(&JetpackThrustSound)) {
        BSSoundHandle_Stop(&JetpackThrustSound);
        JetpackThrustSound = BSSoundHandle_NullHandle;
    }
    if (JetpackUtils::GetJetpackThrustSound()) {
        bool has3D = target->methods->Get3D(target, false) != 0;
        float distance = has3D ? BSAudioManager_QInstance().GetListenerDistance(target->data.Location) : 0.0f;
        BSAudioManager_GetSoundHandle(&BSAudioManager_QInstance(), JetpackThrustSound, *JetpackUtils::GetJetpackThrustSound(), distance, 16, 0);
        if (has3D) BSSoundHandle_SetObjectToFollow(&JetpackThrustSound, target->methods->GetCurrent3D(target));
        BSSoundHandle_Play(&JetpackThrustSound);
    }
    if (!bJetpackInitialThrustOnlyOnTakeoff_uValue_str) fJetpackActiveTime = 0.0f;
    bJetpackThrustActive = true;
}
#pragma pop_macro("HK_MASKTOCMP_F")
