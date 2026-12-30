// Functions of game/ai/camera/VATSCameraState in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include <math.h>
#include <emmintrin.h>
#include "NiExtraData.h"
#include "NiPointer.h"
#include "IAnimationGraphManagerHolder.h"
#include "types/NiTimeController.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/TESObjectCELL.h"
#include "types/CameraCollisionRig.h"

// @f4 0x1412565e0  game/ai/camera/VATSCameraState.cpp:57
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_VATSCameraState_Update {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern const __m128 DirectX_g_XMInfinity;   // DirectX::g_XMInfinity

// gamebryo/corelibs/nimain/nipoint3.h: the SIMD point (16-byte aligned, w unused)
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
    }
    NiPoint3A(const NiPoint3A& arPoint) { _mm_store_ps(&x, arPoint.GetVector()); }
    NiPoint3A(__m128 akVector) { _mm_store_ps(&x, akVector); }

    const NiPoint3A& operator=(const NiPoint3A& arPoint)
    {
        _mm_store_ps(&x, arPoint.GetVector());
        return *this;
    }
    const NiPoint3A& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    __m128 GetVector() const { return _mm_load_ps(&x); }

    NiPoint3A operator+(const NiPoint3A& arPoint) const { return NiPoint3A(_mm_add_ps(GetVector(), arPoint.GetVector())); }
    NiPoint3A operator-(const NiPoint3A& arPoint) const { return NiPoint3A(_mm_sub_ps(GetVector(), arPoint.GetVector())); }
    NiPoint3A operator*(float afScalar) const { return NiPoint3A(_mm_mul_ps(GetVector(), _mm_set_ps1(afScalar))); }
    NiPoint3A& operator+=(const NiPoint3A& arPoint)
    {
        _mm_store_ps(&x, _mm_add_ps(GetVector(), arPoint.GetVector()));
        return *this;
    }

    float Dot(const NiPoint3A& arPoint) const
    {
        __m128 kDot = _mm_mul_ps(GetVector(), arPoint.GetVector());
        __m128 kTemp = _mm_shuffle_ps(kDot, kDot, _MM_SHUFFLE(2, 1, 2, 1));
        kDot = _mm_add_ss(kDot, kTemp);
        kTemp = _mm_shuffle_ps(kTemp, kTemp, _MM_SHUFFLE(1, 1, 1, 1));
        kDot = _mm_add_ss(kDot, kTemp);
        kDot = _mm_shuffle_ps(kDot, kDot, _MM_SHUFFLE(0, 0, 0, 0));
        return _mm_cvtss_f32(kDot);
    }

    float Length() const
    {
        const __m128 kVector = GetVector();
        __m128 kLengthSq = _mm_mul_ps(kVector, kVector);
        __m128 kTemp = _mm_shuffle_ps(kLengthSq, kLengthSq, _MM_SHUFFLE(1, 2, 1, 2));
        kLengthSq = _mm_add_ss(kLengthSq, kTemp);
        kTemp = _mm_shuffle_ps(kTemp, kTemp, _MM_SHUFFLE(1, 1, 1, 1));
        kLengthSq = _mm_add_ss(kLengthSq, kTemp);
        kLengthSq = _mm_shuffle_ps(kLengthSq, kLengthSq, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 kLength = _mm_sqrt_ps(kLengthSq);
        return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(DirectX_g_XMInfinity, kLength), kLength));
    }

    void Unitize()
    {
        const __m128 kVector = GetVector();
        __m128 kLengthSq = _mm_mul_ps(kVector, kVector);
        __m128 kTemp = _mm_shuffle_ps(kLengthSq, kLengthSq, _MM_SHUFFLE(2, 1, 2, 1));
        kLengthSq = _mm_add_ss(kLengthSq, kTemp);
        kTemp = _mm_shuffle_ps(kTemp, kTemp, _MM_SHUFFLE(1, 1, 1, 1));
        kLengthSq = _mm_add_ss(kLengthSq, kTemp);
        kLengthSq = _mm_shuffle_ps(kLengthSq, kLengthSq, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 kLength = _mm_sqrt_ps(kLengthSq);
        __m128 kResult = _mm_div_ps(kVector, kLength);
        kResult = _mm_and_ps(kResult, _mm_cmpneq_ps(kLength, _mm_setzero_ps()));
        kResult = _mm_and_ps(kResult, _mm_cmpneq_ps(DirectX_g_XMInfinity, kLength));
        _mm_store_ps(&x, kResult);
    }

    unsigned char pad_000c[0x4];
};

inline NiPoint3A operator-(const NiPoint3& arA, const NiPoint3A& arB)
{
    NiPoint3A kResult;
    kResult.x = arA.x - arB.x;
    kResult.y = arA.y - arB.y;
    kResult.z = arA.z - arB.z;
    return kResult;
}

class NiPoint4 {
public:
    __m128 Packed() const { return _mm_load_ps(&x); }
    NiPoint4& operator=(const NiPoint4& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        w = arOther.w;
        return *this;
    }

    float x;   // 0x0
    float y;   // 0x4
    float z;   // 0x8
    float w;   // 0xc
};

class __declspec(align(16)) NiMatrix3 {
public:
    void FromEulerAnglesZXY(float afZAngle, float afXAngle, float afYAngle);

    NiMatrix3 operator*(const NiMatrix3& arMat) const
    {
        NiMatrix3 result;
        __m128 axis0 = entry[0].Packed();
        __m128 axis1 = entry[1].Packed();
        __m128 axis2 = entry[2].Packed();
        __m128 row0 = arMat.entry[0].Packed();
        __m128 row1 = arMat.entry[1].Packed();
        __m128 x0 = _mm_mul_ps(_mm_shuffle_ps(row0, row0, 0x00), axis0);
        __m128 x1 = _mm_mul_ps(_mm_shuffle_ps(row1, row1, 0x00), axis0);
        __m128 y0 = _mm_mul_ps(_mm_shuffle_ps(row0, row0, 0x55), axis1);
        __m128 y1 = _mm_mul_ps(_mm_shuffle_ps(row1, row1, 0x55), axis1);
        __m128 z0 = _mm_mul_ps(_mm_shuffle_ps(row0, row0, 0xaa), axis2);
        __m128 z1 = _mm_mul_ps(_mm_shuffle_ps(row1, row1, 0xaa), axis2);
        // Q14: row 0 starts as its x term in the product and is read back
        _mm_store_ps(&result.entry[0].x, x0);
        __m128 sum0 = _mm_add_ps(y0, _mm_load_ps(&result.entry[0].x));
        __m128 sum1 = _mm_add_ps(y1, x1);
        __m128 out0 = _mm_add_ps(sum0, z0);
        _mm_store_ps(&result.entry[0].x, out0);
        __m128 out1 = _mm_add_ps(sum1, z1);
        _mm_store_ps(&result.entry[1].x, out1);
        __m128 row2 = arMat.entry[2].Packed();
        __m128 x2 = _mm_mul_ps(_mm_shuffle_ps(row2, row2, 0x00), axis0);
        __m128 y2 = _mm_mul_ps(_mm_shuffle_ps(row2, row2, 0x55), axis1);
        __m128 z2 = _mm_mul_ps(_mm_shuffle_ps(row2, row2, 0xaa), axis2);
        __m128 sum2 = _mm_add_ps(y2, x2);
        __m128 out2 = _mm_add_ps(sum2, z2);
        _mm_store_ps(&result.entry[2].x, out2);
        return result;
    }

    NiPoint3A operator*(const NiPoint3A& arPoint) const
    {
        const __m128 kPoint = arPoint.GetVector();
        return NiPoint3A(_mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(kPoint, kPoint, 0x00), entry[0].Packed()), _mm_mul_ps(_mm_shuffle_ps(kPoint, kPoint, 0x55), entry[1].Packed())), _mm_mul_ps(_mm_shuffle_ps(kPoint, kPoint, 0xaa), entry[2].Packed())));
    }

    NiPoint4 entry[3];   // 0x0
};

class NiQuaternion;
// NiQuaternion::ToRotation
void NiQuaternion_ToRotation(const NiQuaternion* apQuat, NiMatrix3& arMatrix);

class NiQuaternion {
public:
    void ToRotation(NiMatrix3& arRotation) const { NiQuaternion_ToRotation(this, arRotation); }

    float m_fW;   // 0x0
    float m_fX;   // 0x4
    float m_fY;   // 0x8
    float m_fZ;   // 0xc
};

void NiQuaternion_ToRotation(const NiQuaternion* apQuat, NiMatrix3& arMatrix)
{
    const float fX2 = apQuat->m_fX + apQuat->m_fX;
    const float fY2 = apQuat->m_fY + apQuat->m_fY;
    const float fZ2 = apQuat->m_fZ + apQuat->m_fZ;
    const float fWX = apQuat->m_fW * fX2;
    const float fWY = apQuat->m_fW * fY2;
    const float fWZ = apQuat->m_fW * fZ2;
    const float fXX = apQuat->m_fX * fX2;
    const float fXY = apQuat->m_fX * fY2;
    const float fXZ = apQuat->m_fX * fZ2;
    const float fYY = apQuat->m_fY * fY2;
    const float fYZ = apQuat->m_fY * fZ2;
    const float fZZ = apQuat->m_fZ * fZ2;
    arMatrix.entry[0].x = 1.0f - (fYY + fZZ);
    arMatrix.entry[0].y = fXY - fWZ;
    arMatrix.entry[0].z = fXZ + fWY;
    arMatrix.entry[1].x = fXY + fWZ;
    arMatrix.entry[1].y = 1.0f - (fXX + fZZ);
    arMatrix.entry[1].z = fYZ - fWX;
    arMatrix.entry[2].x = fXZ - fWY;
    arMatrix.entry[2].y = fYZ + fWX;
    arMatrix.entry[2].z = 1.0f - (fXX + fYY);
}


struct NiTransform {
    NiMatrix3 m_Rotate;      // 0x0
    NiPoint3 m_Translate;    // 0x30
    float m_fScale;          // 0x3c
};

class NiNode;

class NiUpdateData {
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), pContext(0), uiFlags(0) {}

    float fTime;                  // 0x0
    const class NiAVObject* pCamera;   // 0x8
    void* pContext;               // 0x10
    uint32_t uiFlags;             // 0x18
};

class NiAVObject : public NiRefObject {
public:
    void Update(NiUpdateData& arData);

    BSFixedString m_kName;              // 0x10
    NiTimeController* m_spControllers;  // 0x18
    NiExtraData** m_ppkExtra;           // 0x20
    NiNode* m_pkParent;                 // 0x28
    NiTransform m_kLocal;               // 0x30
    NiTransform m_kWorld;               // 0x70
};

class NiNode : public NiAVObject {};


namespace BSSpring {
    template <class T>
    class SpringState {
    public:
        void Simulate(float afDeltaTime, const T& arTarget)
        {
            const T kDelta = Value - arTarget;
            const float fOmega = sqrtf(fSpringConstant);
            const float fExp = expf(-fOmega * afDeltaTime);
            const T kNewValue = (kDelta + (Velocity + fOmega * kDelta) * afDeltaTime) * fExp;
            Velocity = (Velocity - (Velocity * fOmega + kDelta * fSpringConstant) * afDeltaTime) * fExp;
            Value = kNewValue + arTarget;
        }

        T Value;                 // 0x0
        T Velocity;              // 0x4
        float fSpringConstant;   // 0x8
    };
}

class CFilter {
public:
    uint32_t QSystemGroup() const { return uiFilter >> 16; }

    uint32_t uiFilter;   // 0x0
};

namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
    struct Event;
}
class TESBoundObject;


// shared/tesforms/world/tesobjectrefr.h:288
struct __declspec(align(16)) OBJ_REFR {
    NiPoint3A Angle;                     // 0x0
    NiPoint3A Location;                  // 0x10
    TESBoundObject* pObjectReference;    // 0x20
};

// shared/tesforms/world/tesobjectrefr.h:367 (the members this function uses)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObject);
    NiMatrix3& GetOrientation(NiMatrix3& arMatrix) const;
    const NiPoint3A& GetPosition() const { return data.Location; }

    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;                // 0xc0
};

class Actor : public TESObjectREFR {
public:
    CFilter GetCollisionFilter() const;
    bool IsImmobile() const;
};

class PlayerCharacter : public Actor {};

extern PlayerCharacter* pPlayer_2;   // PlayerCharacter singleton

class BGSCameraShot {
public:
    NiAVObject* GetLocationNode() const;   // BGSCameraShot::GetTargetNode
    NiAVObject* GetTargetNode() const;   // BGSCameraShot::GetTargetNode
};

class VATS {
public:
    BGSCameraShot* GetCurrentCamera() const;
};

extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;   // VATS::pinstanceS


namespace MovementUtils {
    float ComputeHeadingFromVector(const NiPoint3& arVector);
    float ComputePitchFromVector(const NiPoint3& arVector);
    float ComputeHeadingOffsetBetweenVectors(const NiPoint3& arFrom, const NiPoint3& arTo);
    float ComputePitchOffsetBetweenVectors(const NiPoint3& arFrom, const NiPoint3& arTo);
}

extern const NiPoint3 NiPoint3_UNIT_Y;   // NiPoint3::UNIT_Y
extern float appTimer_fRealTimeDelta;            // frame time
extern SettingT<INISettingCollection> fCameraCasterMinTargetHeight_G;   // fCameraCasterMinTargetHeight:Camera
extern SettingT<GameSettingCollection> fVATSCameraCasterSpringStrength_G;

class TESCameraState;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;

class TESCamera {
public:
    virtual ~TESCamera();
    bool GetCameraRoot(NiPointer<NiNode>& arRoot);
};

class PlayerCamera : public TESCamera {
public:
    bool ApplyCameraCaster(const NiPoint3& arFrom, NiPoint3& arCameraPos, Actor*& arCollidedActorP, NiPoint3* apCameraThroughPoint);
    void CollideAndFadeOutActor(NiPoint3& arCameraPos, Actor*& arCollidedActorP, bool abSkipFade);
};

class TESCameraState {
public:
    virtual ~TESCameraState();
    virtual void UnresolvedSlot01();
    virtual void UnresolvedSlot02();
    virtual void UnresolvedSlot03();
    virtual void UnresolvedSlot04();
    virtual void UnresolvedSlot05();
    virtual void UnresolvedSlot06();
    virtual void UnresolvedSlot07();
    virtual void UnresolvedSlot08();
    virtual void Begin();
    virtual void End();
    virtual void Update(BSTSmartPointer<TESCameraState>& arNextState);
    virtual void GetRotation(NiQuaternion& arRotation) const;
    virtual void GetTranslation(NiPoint3& arTranslation) const;

    bool inputEventHandlingEnabled;   // 0x8
    uint32_t refCount;                // 0xc
    uint64_t uiUnk10;                 // 0x10
    TESCamera* camera;                // 0x18
    uint32_t stateID;                 // 0x20
};

class VATSCameraState : public TESCameraState {
public:
    virtual void Update(BSTSmartPointer<TESCameraState>& arNextState);

    CameraCollisionRig CollisionRig;                 // 0x28
    NiPoint3 VATSRotation;                           // 0x30
    NiPoint3 VATSTranslation;                        // 0x3c
    NiAVObject* pPrevCamLocationObj;                 // 0x48
    BSSpring::SpringState<float> CollisionAdjustment;   // 0x50
};

// src: PC_PDB_2019 0x1412565e0
void VATSCameraState::Update(BSTSmartPointer<TESCameraState>&)
{
    NiPoint3 translation;
    GetTranslation(translation);
    NiQuaternion newRotation;
    GetRotation(newRotation);

    NiPointer<NiNode> spcameraRoot;
    if (camera->GetCameraRoot(spcameraRoot)) {
        BGSCameraShot* pcameraShot = BSTSingletonSDMBase_pinstanceS_VATS->GetCurrentCamera();
        NiAVObject* pcamLocationObj = pcameraShot ? pcameraShot->GetLocationNode() : 0;
        NiPoint3A casterOrigin = translation;
        unsigned int uiCollisionGroup = pPlayer_2->GetCollisionFilter().QSystemGroup();

        if (pcamLocationObj) {
            casterOrigin = pcamLocationObj->m_kWorld.m_Translate;
            TESObjectREFR* pcamRef = TESObjectREFR::FindReferenceFor3D(pcamLocationObj);
            if (pcamRef) {
                Actor* pcamActor = pcamRef->cFormType == 0x41 ? static_cast<Actor*>(pcamRef) : 0;
                if (pcamActor && pcamActor->IsImmobile()) {
                    NiMatrix3 actorRot;
                    pcamActor->GetOrientation(actorRot);
                    NiPoint3A actorUp(actorRot.entry[2].Packed());
                    NiPoint3A camRefToLoc = pcamLocationObj->m_kWorld.m_Translate - pcamRef->GetPosition();
                    const float fHeight = fCameraCasterMinTargetHeight_G.uValue.f - camRefToLoc.Dot(actorUp);
                    if (fHeight > 0.0f)
                        casterOrigin += actorUp * fHeight;
                } else {
                    const float fMinHeight = fCameraCasterMinTargetHeight_G.uValue.f + pcamRef->GetPosition().z;
                    if (fMinHeight > casterOrigin.z)
                        casterOrigin.z = fMinHeight;
                }
                if (pcamActor)
                    uiCollisionGroup = pcamActor->GetCollisionFilter().QSystemGroup();
            }
        }

        if (pcamLocationObj != pPrevCamLocationObj)
            CollisionRig.Reset();
        pPrevCamLocationObj = pcamLocationObj;
        CollisionRig.SetCollisionGroup(uiCollisionGroup);
        NiPoint2 rotatePosAdjustment = CollisionRig.CalculateAdjustment();
        CollisionRig.SamplePoints(casterOrigin, translation);

        NiPoint3A camVec = translation - casterOrigin;
        NiPoint3A adjustedPos = NiPoint3_UNIT_Y * camVec.Length();
        NiMatrix3 adjustedRot;
        adjustedRot.FromEulerAnglesZXY(MovementUtils::ComputeHeadingFromVector(camVec) + rotatePosAdjustment.x, rotatePosAdjustment.y - MovementUtils::ComputePitchFromVector(camVec), 0.0f);

        Actor* pcollidedActor = 0;
        adjustedPos = casterOrigin + adjustedRot * adjustedPos;
        NiPoint3A casterEnd = adjustedPos;
        static_cast<PlayerCamera*>(camera)->ApplyCameraCaster(casterOrigin, adjustedPos, pcollidedActor, 0);
        static_cast<PlayerCamera*>(camera)->CollideAndFadeOutActor(adjustedPos, pcollidedActor, false);

        const float fCollisionDist = (adjustedPos - casterEnd).Length();
        CollisionAdjustment.fSpringConstant = fVATSCameraCasterSpringStrength_G.uValue.f;
        if (fCollisionDist > CollisionAdjustment.Value)
            CollisionAdjustment.Value = fCollisionDist;
        else
            CollisionAdjustment.Simulate(appTimer_fRealTimeDelta, fCollisionDist);

        NiPoint3A casterVec = casterOrigin - casterEnd;
        casterVec.Unitize();
        adjustedPos = casterEnd + casterVec * CollisionAdjustment.Value;

        if (pcameraShot && pcameraShot->GetTargetNode())
            pcamLocationObj = pcameraShot->GetTargetNode();

        if (pcamLocationObj) {
            NiPoint3A prevCamTargetVec = pcamLocationObj->m_kWorld.m_Translate - translation;
            NiPoint3A adjustedCamTargetVec = pcamLocationObj->m_kWorld.m_Translate - adjustedPos;
            const float fHeadingOffset = MovementUtils::ComputeHeadingOffsetBetweenVectors(prevCamTargetVec, adjustedCamTargetVec);
            const float fPitchOffset = MovementUtils::ComputePitchOffsetBetweenVectors(prevCamTargetVec, adjustedCamTargetVec);
            NiMatrix3 rot;
            newRotation.ToRotation(rot);
            NiMatrix3 collisionAdjustedRot;
            collisionAdjustedRot.FromEulerAnglesZXY(fHeadingOffset, -fPitchOffset, 0.0f);
            spcameraRoot->m_kLocal.m_Rotate = rot * collisionAdjustedRot;
        }

        translation = adjustedPos;
    }

    spcameraRoot->m_kLocal.m_Translate = translation;
    NiUpdateData update;
    spcameraRoot->Update(update);
}
}   // namespace ns_VATSCameraState_Update
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
