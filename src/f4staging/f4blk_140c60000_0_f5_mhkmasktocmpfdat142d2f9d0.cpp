// src/f4staging/f4blk_140c60000_0_f5_mhkmasktocmpfdat142d2f9d0.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142d2f9d0
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"
#include "TESForm.h"
extern "C" const __declspec(align(16)) int DAT_142d2f9d0[64];

// @f4 0x140c60aa0
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_140c60aa0 {
#define HK_MASKTOCMP_F DAT_142d2f9d0

extern void FUN_141b41ca0(BSFixedString*);
extern void FUN_141b41e60(BSFixedString*);
class Actor;
class BGSAction;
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
        FUN_141b41ca0(&AnimEvent);
        FUN_141b41ca0(&TargetAnimEvent);
        iResult = 0;
        pSequence = 0;
        pAnimObjIdle = 0;
        uiSequenceIndex = 0;
    }
    ~ActionOutput() {
        FUN_141b41e60(&TargetAnimEvent);
        FUN_141b41e60(&AnimEvent);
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

extern bool FUN_141ac8110(BSSoundHandle* self);
extern BSSoundHandle DAT_143841aa8;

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
class NiAVObject;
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
class BSISoundDescriptor { public: virtual ~BSISoundDescriptor(); };
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor { class BGSSoundDescriptor* pImpl; };
namespace JetpackUtils {
    BGSSoundDescriptorForm* GetJetpackThrustSound();
}
class BSAudioManager {
public:
    float GetListenerDistance(const NiPoint3&) const;
};
extern BGSAction* FUN_1401d5090();
extern bool FUN_141ac8150(BSSoundHandle const*);
extern BSAudioManager& FUN_141ac9a70();
extern bool FUN_141aca5d0(BSAudioManager*, BSSoundHandle&, BSISoundDescriptor const&, float, unsigned, void*);
extern void FUN_141ac8720(BSSoundHandle*, NiAVObject*);
extern bool FUN_141ac8040(BSSoundHandle*);
extern float DAT_143786ec4;
extern bool DAT_1436d9c78;

// src: PC_PDB_2019 0x140c60aa0
void JetpackEffect::JetpackStart()
{
    Actor* target = GetTarget();
    if (!target) return;
    bhkCharacterController* controller = target->GetCharController();
    if (!controller) return;
    if (target->IsFalling()) {
        fVelocityModAccumulated = controller->OutVelocity.getComponent(2).getReal() * DAT_143786ec4;
    } else if (fJetpackActiveTime == 0.0f) {
        fVelocityModAccumulated = 0.0f;
    }
    BGSAction* action = FUN_1401d5090();
    TESActionData actionData(ActionInput::Normal, target, action, 0, ActionInput::Data(0));
    actionData.DoIt();
    controller->iFlags |= 0x8000;
    controller->eWantState = 6;
    if (FUN_141ac8150(&JetpackThrustSound)) {
        FUN_141ac8110(&JetpackThrustSound);
        JetpackThrustSound = DAT_143841aa8;
    }
    if (JetpackUtils::GetJetpackThrustSound()) {
        bool has3D = target->methods->Get3D(target, false) != 0;
        float distance = has3D ? FUN_141ac9a70().GetListenerDistance(target->data.Location) : 0.0f;
        FUN_141aca5d0(&FUN_141ac9a70(), JetpackThrustSound, *static_cast<BSISoundDescriptor*>(JetpackUtils::GetJetpackThrustSound()), distance, 16, 0);
        if (has3D) FUN_141ac8720(&JetpackThrustSound, target->methods->GetCurrent3D(target));
        FUN_141ac8040(&JetpackThrustSound);
    }
    if (!DAT_1436d9c78) fJetpackActiveTime = 0.0f;
    bJetpackThrustActive = true;
}
}   // namespace f4m_140c60aa0
#pragma pop_macro("HK_MASKTOCMP_F")
