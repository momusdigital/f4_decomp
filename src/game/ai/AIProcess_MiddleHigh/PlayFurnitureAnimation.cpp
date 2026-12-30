#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "Actor.h"
#include "AIProcess.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include "BSTSingletonImplicit.h"
#include <xmmintrin.h>
#include "shared/SubgraphIdentifier.h"
#include "types/BGSAction.h"
#include "types/BGSAnimationSequencer.h"
#include "types/BGSKeyword.h"
#include "types/MiddleHighProcessData.h"
#include "types/TaskQueueInterface.h"

struct ActionQueue;
class ActionInput {
public:
    enum ACTIONPRIORITY { Normal = 2 };
    struct Data {
        union {
            float fData;
            int iData;
            unsigned uiData;
        };
        Data(float value) : fData(value) {}
    };

protected:
    ActionInput(ACTIONPRIORITY, TESObjectREFR*, BGSAction*, TESObjectREFR*, Data);

public:
    virtual ~ActionInput();
    virtual ActorState* GetActorState() const;
    virtual ActionQueue* GetActionQueue() const;
    virtual BGSAnimationSequencer* GetAnimationSequencer() const;
    // The input constructor owns both references. Only their pointer storage is visible here.
    TESObjectREFR* spRef;
    TESObjectREFR* spTargetRef;
    BGSAction* pAction;
    ACTIONPRIORITY ePriority;
    Data ActionData;
};
class TESIdleForm;
class ActionOutput {
public:
    BSFixedString AnimEvent, TargetAnimEvent;
    int iResult;
    TESIdleForm* pSequence;
    const TESIdleForm* pAnimObjIdle;
    unsigned uiSequenceIndex;
    ActionOutput() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
    virtual ~BGSActionData() {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();
    unsigned uiFlags;
    BGSActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target,
                  Data data)
        : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
    virtual ActorState* GetActorState() const;
    virtual ActionQueue* GetActionQueue() const;
    virtual BGSAnimationSequencer* GetAnimationSequencer() const;
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();
    TESActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target,
                  Data data)
        : BGSActionData(priority, source, action, target, data) {}
};

class BSFurnitureMarker {
public:
    NiPoint3 offset;
    BGSKeyword* actorMustHaveKeyword;
    float heading;
};
class TESIdleForm {
public:
    char idleData[0x50];
    BSFixedString AnimEventName;
};
class BGSDefaultObjectManager {
public:
    char formData[32];
    BGSAction* pObjectArray[394];
};
class TESFurniture {
public:
    const BSFurnitureMarker* GetMarker(unsigned aiMarkerIndex);
};
extern TaskQueueInterface* TaskQueueInterface_pInstance;
// The reference and actor methods below take the object in the first argument slot.
extern bool TESObjectREFR_IsFurniture(TESObjectREFR const *self);
namespace DirectX {
    void XMScalarSinCos(float* pSin, float* pCos, float value);
}
extern bool Actor_SetupTweenerForNextIdleTargetLocAndOrient_SubgraphIdentifier(Actor *self, class TESIdleForm const & arIdle, struct SubgraphIdentifier const & arSubGraphID, class NiPoint3 const & arTargetLocation, class NiPoint3 const & arTargetOrient);
extern void TESObjectREFR_SetLocationOnReference(TESObjectREFR *self, class NiPoint3 const & arPoint);
extern void Actor_SetHeading_float(Actor *self, float afAngle);
extern void TaskQueueInterface_QueueActorSetPosition(TaskQueueInterface *self, class Actor * apActor, class TESObjectCELL * apCell, class NiPoint3 const & aLocation, float afHeading, bool abUpdatePitchRoll, bool aUpdate3dPosition);
extern bool AIProcess_StopCurrentIdle(AIProcess *self, class Actor & arActor, bool abInstant, bool abKillFlavor);
extern bool Actor_IsMovementAnimationDriven(Actor const *self);
extern void Actor_InitTweeningCorrection(Actor *self);
extern void Actor_ClearTweenerData(Actor *self);

extern const __m128 DirectX_g_XMNegateX;
extern const __m128 DirectX_g_XMMask3;
extern const __m128 DirectX_g_XMMaskW;

struct XMMATRIX {
    __m128 r[4];
    XMMATRIX() {}
};

static inline XMMATRIX RotationZ(const float& angle) {
    XMMATRIX rotation;
    float sinAngle, cosAngle;
    DirectX::XMScalarSinCos(&sinAngle, &cosAngle, -angle);
    __m128 cs = _mm_unpacklo_ps(_mm_set_ss(cosAngle), _mm_set_ss(sinAngle));
    rotation.r[0] = cs;
    rotation.r[1] = _mm_mul_ps(_mm_shuffle_ps(cs, cs, _MM_SHUFFLE(3,2,0,1)), DirectX_g_XMNegateX);
    rotation.r[2] = _mm_set_ps(0.f, 1.f, 0.f, 0.f);
    rotation.r[3] = _mm_set_ps(1.f, 0.f, 0.f, 0.f);
    return rotation;
}

static inline __m128 RotateRow(const XMMATRIX& rotation, __m128 row) {
    const __m128& x = _mm_mul_ps(_mm_shuffle_ps(row, row, _MM_SHUFFLE(0,0,0,0)), rotation.r[0]);
    const __m128& y = _mm_mul_ps(_mm_shuffle_ps(row, row, _MM_SHUFFLE(1,1,1,1)), rotation.r[1]);
    const __m128& z = _mm_mul_ps(_mm_shuffle_ps(row, row, _MM_SHUFFLE(2,2,2,2)), rotation.r[2]);
    return _mm_add_ps(_mm_add_ps(x, y), z);
}

static inline XMMATRIX Multiply(XMMATRIX& parentRotation, XMMATRIX& localRotation, const NiTransform& local) {
    XMMATRIX result;
    result.r[0] = RotateRow(parentRotation, localRotation.r[0]);
    result.r[1] = RotateRow(parentRotation, localRotation.r[1]);
    result.r[2] = RotateRow(parentRotation, localRotation.r[2]);
    localRotation.r[3] = _mm_load_ps(&local.m_Translate.x);
    __m128 parentPosition = parentRotation.r[3];
    __m128 localPosition = localRotation.r[3];
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(localPosition, localPosition, _MM_SHUFFLE(1,1,1,1)), parentRotation.r[1]);
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(localPosition, localPosition, _MM_SHUFFLE(0,0,0,0)), parentRotation.r[0]);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(localPosition, localPosition, _MM_SHUFFLE(2,2,2,2)), parentRotation.r[2]);
    __m128 rotated = _mm_add_ps(_mm_add_ps(x, y), z);
    __m128 positionAndScale = _mm_or_ps(_mm_and_ps(DirectX_g_XMMask3, rotated), _mm_and_ps(DirectX_g_XMMaskW, localPosition));
    __m128 scaled = _mm_mul_ps(positionAndScale, _mm_shuffle_ps(parentPosition, parentPosition, _MM_SHUFFLE(3,3,3,3)));
    result.r[3] = _mm_add_ps(scaled, _mm_and_ps(DirectX_g_XMMask3, parentPosition));
    return result;
}

static inline void Compose(NiTransform& tween, XMMATRIX& parentRotation, XMMATRIX& localRotation, const NiTransform& local) {
    parentRotation.r[3] = _mm_load_ps(&tween.m_Translate.x);
    const XMMATRIX result = Multiply(parentRotation, localRotation, local);
    // Initialize the output scale before writing the packed translation and scale.
    tween.m_fScale = 1.f;
    _mm_store_ps(tween.m_Rotate.m_pEntry[0].m_pt, result.r[0]);
    _mm_store_ps(tween.m_Rotate.m_pEntry[1].m_pt, result.r[1]);
    _mm_store_ps(tween.m_Rotate.m_pEntry[2].m_pt, result.r[2]);
    _mm_store_ps(&tween.m_Translate.x, result.r[3]);
}

static inline NiPoint3 TweenRotation(const NiTransform& tweenXForm) {
    float fangleX, fangleY, fangleZ;
    tweenXForm.m_Rotate.ToEulerAnglesZXY(fangleZ, fangleX, fangleY);
    return NiPoint3(0.f, 0.f, fangleZ);
}

namespace {
static inline TESFurniture* GetBaseFurniture(const TESObjectREFR& reference) {
    return reinterpret_cast<TESFurniture*>(reference.data.pObjectReference);
}

// src: PC_PDB_2019 0x140e85680
bool PlayFurnitureAnimation(AIProcess& arProcess, Actor& arActor, const TESObjectREFR& arFurnitureRef,
                            const NiPoint3& arEntryPoint, float afEntryHeading, const TESIdleForm* apFurnitureIdle,
                            const SubgraphIdentifier& arSubGraphID) {
    BGSDefaultObjectManager& defaults = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
    TESActionData actionData(ActionInput::Normal, &arActor, defaults.pObjectArray[138],
                             0, ActionInput::Data(0.f));
    bool tweening = false;
    if (apFurnitureIdle) {
        TESFurniture* furniture = TESObjectREFR_IsFurniture(&arFurnitureRef) ? GetBaseFurniture(arFurnitureRef) : 0;
        if (furniture) {
            const BSFurnitureMarker* marker = furniture->GetMarker(arProcess.pMiddleHigh ?
                arProcess.pMiddleHigh->iCurrentFurnitureMarkerId : ~0u);
            if (marker) {
                NiTransform tweenXForm, markerXForm;
                XMMATRIX furnRotation = RotationZ(arFurnitureRef.data.Angle.z);
                tweenXForm.m_Translate = arFurnitureRef.data.Location;
                tweenXForm.m_fScale = 1.f;
                markerXForm.m_Translate = marker->offset;
                XMMATRIX markerRotation = RotationZ(marker->heading);
                markerXForm.m_fScale = 1.f;
                Compose(tweenXForm, furnRotation, markerRotation, markerXForm);
                NiPoint3 tweenRotation = TweenRotation(tweenXForm);
                tweening = Actor_SetupTweenerForNextIdleTargetLocAndOrient_SubgraphIdentifier(&arActor, *apFurnitureIdle, arSubGraphID,
                                         tweenXForm.m_Translate, tweenRotation);
            }
        }
        if (!tweening) {
            TESObjectREFR_SetLocationOnReference(&arActor, arEntryPoint);
            Actor_SetHeading_float(&arActor, afEntryHeading);
            TaskQueueInterface_QueueActorSetPosition(TaskQueueInterface_pInstance, &arActor, arActor.pParentCell, arEntryPoint, afEntryHeading, false, false);
        }
        AIProcess_StopCurrentIdle(&arProcess, arActor, false, true);
        actionData.AnimEvent = apFurnitureIdle->AnimEventName;
    }
    actionData.pAnimObjIdle = apFurnitureIdle;
    if (tweening && Actor_IsMovementAnimationDriven(&arActor))
        Actor_InitTweeningCorrection(&arActor);
    bool result = actionData.DoIt();
    if (!result)
        Actor_ClearTweenerData(&arActor);
    return result;
}
}
