#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "stddef.h"
#include "BSFixedString.h"
#include "shared/HandleManager.h"
#include "hkbContext.h"

class TESObjectREFR;
class Actor;
class NiAVObject;

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator*(float scalar) const { return NiPoint3(x * scalar, scalar * y, scalar * z); }

    float x;
    float y;
    float z;
};

struct NiPoint3A
{
    float x;
    float y;
    float z;
    float w;
};

class NiTransform
{
public:
    float rotate[3][4];
    NiPoint3 translate;
    float scale;
};

// Reference count block embedded in every reference; the low ten bits count.
struct BSHandleRefObject
{
    void** vtable;
    int refCount;

    void DecRef()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if ((newRefCount & 0x3ff) == 0)
            reinterpret_cast<void (*)(BSHandleRefObject*)>(vtable[1])(this);
    }
};

template <int Bits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int handle;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : ptr(0) {}

    T* ptr;
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    NiPointer<T> get() const;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& smartPointer);
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& smartPointer);
};

// Resolves the handle to a counted pointer; null when the reference is gone.
template <class T, class Handle>
inline NiPointer<T> BSPointerHandle<T, Handle>::get() const
{
    NiPointer<T> smartPointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, smartPointer);
    return smartPointer;
}

class ExtraDataList
{
public:
    void GetDirectAtTarget(ObjectRefHandle& target) const;
};

struct ActorMovementData
{
    ActorMovementData();

    char unk00[0x18];
    float HandlerData_RotationSpeed_z;
    char unk1C[0x2c];
};

class AIProcess
{
public:
    ObjectRefHandle GetCurrentHeadTrackTarget() const;
    bool GetMovementOutputData(ActorMovementData& data) const;
};

class TESObjectREFR
{
public:
    void** vtable;
    char unk08[0x12];
    uint8_t formType;
    char unk1B[5];
    BSHandleRefObject handleRef;
    char unk30[0xa0];
    NiPoint3A location;
    char unkE0[0x20];
    ExtraDataList* extraList;
};

class Actor : public TESObjectREFR
{
public:
    float GetLooking() const;
    bool IsGraphDriven() const;
    bool GetLookAtTarget(NiPoint3& target) const;
    void GetActorTransform(NiTransform& transform) const;

    char unk108[0x1f8];
    AIProcess* currentProcess;
};

class VATS
{
public:
    float GetPlayerUpdateMult() const;
};

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* root, const BSFixedString& name, bool recurse, bool testScenegraph);
};

class NiAVObject
{
public:
    char unk00[0xa0];
    NiPoint3 worldTranslate;
};

namespace MovementUtils
{
    void ComputeDirectionFromEulerAngles(const NiPoint3& angles, NiPoint3& direction);
}

hkQsTransformf& NI2HKNS(hkQsTransformf& out, const NiTransform& in);

class BShkbAnimationGraph
{
public:
    char unk000[0x380];
    TESObjectREFR* holder;
};

class hkbBehaviorGraph
{
public:
    char unk00[0x30];
    BShkbAnimationGraph* userData;
};

class hkbCharacter
{
public:
    char unk00[0x80];
    hkbBehaviorGraph* behaviorGraph;
};

class hkbNode;
class hkbEventQueue;
class hkbSharedEventQueue;
class hkbGeneratorOutputListener;
class hkbSyncVariableSetup;
class hkbNodeInternalStateInfo;
class hkbPhysicsInterface;
class hkbAttachmentManager;

static_assert(sizeof(hkbContext) == 96, "hkbContext is 96 bytes");
static_assert(offsetof(Actor, currentProcess) == 0x300, "Actor::currentProcess");
static_assert(offsetof(TESObjectREFR, extraList) == 0x100, "TESObjectREFR::extraList");

class BSDirectAtModifier
{
public:
    // Enumerator names describe how this function treats each value.
    enum CONTEXT
    {
        CONTEXT_NONE,
        CONTEXT_HEADTRACK,
        CONTEXT_LOOK_A,
        CONTEXT_LOOK_B,
        CONTEXT_LOOK_C
    };
};

class BSIDirectAtModifierSingleton
{
public:
    virtual ~BSIDirectAtModifierSingleton();
};

class BSDirectAtModifierInterface : public BSIDirectAtModifierSingleton
{
private:
    virtual void GetTargetInfoImpl(const hkbContext& arContext, BSDirectAtModifier::CONTEXT aContext, hkBool& arHasTarget, hkVector4f& arLocation, hkQsTransformf& arWorldTransform);
};

extern Actor* TESObjectREFR_pPlayerRefr;
extern Actor* pPlayer_2;
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern float appTimer_fDelta;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float real_457a0000;
extern float real_3f800000;
extern unsigned int BSUntypedPointerHandle_21_5_hNull;
extern BSFixedString FixedStrings_strWeapon;
extern __m128 DirectX_g_XMMask3;

// Frame time step accessor.
inline float GetFrameDelta() { return appTimer_fDelta; }

// src: PC_PDB_2019 0x140f9ac50
// Finds what the character should direct at: the head track target, the look-at point (for the
// player, a point along the view direction), or else the reference's own direct-at target.
void BSDirectAtModifierInterface::GetTargetInfoImpl(const hkbContext& arContext, BSDirectAtModifier::CONTEXT aContext, hkBool& arHasTarget, hkVector4f& arLocation, hkQsTransformf& arWorldTransform)
{
    arHasTarget = false;
    hkbBehaviorGraph* behavior;
    behavior = arContext.m_rootBehavior;
    if (!behavior) {
        behavior = arContext.m_character->behaviorGraph;
        if (!behavior)
            return;
    }
    BShkbAnimationGraph* graph = behavior->userData;
    if (!graph)
        return;
    TESObjectREFR* ptarget = graph->holder;
    if (!ptarget)
        return;
    Actor* actor = ptarget->formType == 0x41 ? static_cast<Actor*>(ptarget) : 0;
    if (actor) {
        if (aContext != BSDirectAtModifier::CONTEXT_HEADTRACK) {
            if (aContext >= BSDirectAtModifier::CONTEXT_LOOK_A && aContext <= BSDirectAtModifier::CONTEXT_LOOK_C) {
                NiPoint3 target(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z);
                if (actor == TESObjectREFR_pPlayerRefr) {
                    Actor* player = pPlayer_2;
                    NiPoint3 dir(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z);
                    float heading = ((float (*)(Actor*))player->vtable[0x638 / 8])(player);
                    NiPoint3 angles;
                    angles.x = player->GetLooking();
                    angles.y = 0;
                    angles.z = heading;
                    if (pPlayer_2->IsGraphDriven()) {
                        ActorMovementData moveData;
                        if (pPlayer_2->currentProcess != 0) {
                            pPlayer_2->currentProcess->GetMovementOutputData(moveData);
                            angles.z += BSTSingletonSDMBase_pinstanceS_VATS->GetPlayerUpdateMult() * (GetFrameDelta() * moveData.HandlerData_RotationSpeed_z);
                        }
                    }
                    MovementUtils::ComputeDirectionFromEulerAngles(angles, dir);
                    NiPoint3 offset;
                    offset = dir * real_457a0000;
                    __declspec(align(16)) NiPoint3A offsetA;
                    offsetA.x = offset.x;
                    offsetA.y = offset.y;
                    offsetA.z = offset.z;
                    __m128 sum = _mm_add_ps(_mm_load_ps(&pPlayer_2->location.x), _mm_load_ps(&offsetA.x));

                    __declspec(align(16)) NiPoint3A total;
                    _mm_store_ps(&total.x, sum);
                    arHasTarget = true;
                    target.x = total.x;
                    target.y = total.y;
                    target.z = total.z;
                } else {
                    arHasTarget = actor->GetLookAtTarget(target);
                }
                if (arHasTarget) {
                    arLocation(0) = target.x;
                    arLocation(1) = target.y;
                    arLocation(3) = 0;
                    arLocation(2) = target.z;
                }
            }
        } else {
            arHasTarget = false;
            if (actor->currentProcess) {
                NiPointer<TESObjectREFR> sptarget = actor->currentProcess->GetCurrentHeadTrackTarget().get();
                TESObjectREFR* held = sptarget.ptr;
                if (held != 0) {
                    Actor* otherActor;
                    otherActor = held->formType == 0x41 ? static_cast<Actor*>(held) : 0;
                    if (otherActor && otherActor != actor) {
                        NiAVObject* root = ((NiAVObject* (*)(Actor*, int))otherActor->vtable[0x458 / 8])(otherActor, 0);
                        bool recurse = true;
                        NiAVObject* object = BSUtilities::GetObjectByName(root, FixedStrings_strWeapon, recurse, recurse);
                        if (object) {
                            arHasTarget = true;
                            arLocation(0) = object->worldTranslate.x;
                            arLocation(1) = object->worldTranslate.y;
                            arLocation(2) = object->worldTranslate.z;
                            arLocation(3) = 0;
                        }
                    }
                }
                if (held)
                    held->handleRef.DecRef();
            }
        }
    }
    if (!arHasTarget) {
        ObjectRefHandle htarget;
        htarget.handle = BSUntypedPointerHandle_21_5_hNull;
        ptarget->extraList->GetDirectAtTarget(htarget);
        NiPointer<TESObjectREFR> sptarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(htarget, sptarget);
        if (sptarget.ptr) {
            arLocation.m_quad = _mm_and_ps(_mm_load_ps(&sptarget.ptr->location.x), DirectX_g_XMMask3);
            arHasTarget = true;
            sptarget.ptr->handleRef.DecRef();
        }
    }
    __declspec(align(16)) NiTransform characterNiTransform;
    characterNiTransform.scale = real_3f800000;
    if (actor)
        actor->GetActorTransform(characterNiTransform);
    else
        ((void (*)(TESObjectREFR*, NiTransform*))ptarget->vtable[0x490 / 8])(ptarget, &characterNiTransform);
    NI2HKNS(arWorldTransform, characterNiTransform);
}
