// Functions of game/ai/camera/AutoVanityState in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint2.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <math.h>
#include "NiPointer.h"
#include "NiExtraData.h"
#include "types/NiTimeController.h"

// @f4 0x141241c90  game/ai/camera/AutoVanityState.cpp:80
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#define NIPOINT3COPY_SPECIAL_MEMBERS

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;


class NiMatrix3 {
public:
    struct Row {
        float x, y, z, w;
    };
    NiMatrix3& operator=(const NiMatrix3& other)
    {
        entry[0].x = other.entry[0].x; entry[0].y = other.entry[0].y; entry[0].z = other.entry[0].z; entry[0].w = other.entry[0].w;
        entry[1].x = other.entry[1].x; entry[1].y = other.entry[1].y; entry[1].z = other.entry[1].z; entry[1].w = other.entry[1].w;
        entry[2].x = other.entry[2].x; entry[2].y = other.entry[2].y; entry[2].z = other.entry[2].z; entry[2].w = other.entry[2].w;
        return *this;
    }
    Row entry[3];
};

class NiQuaternion;
// NiQuaternion::ToRotation
void NiQuaternion_ToRotation(const NiQuaternion* apQuat, NiMatrix3& arMatrix);

class NiQuaternion {
public:
    void ToRotation(NiMatrix3& matrix) const { NiQuaternion_ToRotation(this, matrix); }

    float w, x, y, z;
};

void NiQuaternion_ToRotation(const NiQuaternion* apQuat, NiMatrix3& arMatrix)
{
    const float fX2 = apQuat->x + apQuat->x;
    const float fY2 = apQuat->y + apQuat->y;
    const float fZ2 = apQuat->z + apQuat->z;
    const float fWX = apQuat->w * fX2;
    const float fWY = apQuat->w * fY2;
    const float fWZ = apQuat->w * fZ2;
    const float fXX = apQuat->x * fX2;
    const float fXY = apQuat->x * fY2;
    const float fXZ = apQuat->x * fZ2;
    const float fYY = apQuat->y * fY2;
    const float fYZ = apQuat->y * fZ2;
    const float fZZ = apQuat->z * fZ2;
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


class NiNode;
class NiAVObject;

class NiUpdateData {
public:
    NiUpdateData() : time(0.0f), camera(0), context(0), flags(0) {}

private:
    float time;
    const NiAVObject* camera;
    void* context;
    uint32_t flags;
};

class NiAVObject : public NiRefObject {
public:
    void Update(NiUpdateData& update);

    BSFixedString name;
    NiTimeController* controllers;
    NiExtraData** extraData;
    NiNode* parent;
    NiMatrix3 localRotate;     // 0x30
    NiPoint3 localTranslate;   // 0x60
    float localScale;          // 0x6c
    NiMatrix3 worldRotate;     // 0x70
    NiPoint3 worldTranslate;   // 0xa0
};

class NiNode : public NiAVObject {};

class TESCameraState;

class TESCamera {
public:
    virtual ~TESCamera();
    bool GetCameraRoot(NiPointer<NiNode>& root);

protected:
    NiPoint2 rotation;
    NiPoint3 translation;
    float zoom;
    NiNode* cameraRoot;
    TESCameraState* currentState;
    bool enabled;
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
    virtual void Update(BSTSmartPointer<TESCameraState>& nextState);
    virtual void GetRotation(NiQuaternion& rotation);
    virtual void GetTranslation(NiPoint3& translation);

public:
    bool inputEventHandlingEnabled;
    uint32_t refCount;
    uint64_t uiUnk10;
    TESCamera* camera;
    uint32_t stateID;
    uint32_t uiUnk24;
};


extern float fAutoVanityIncrement_G_uValue_str;
extern float appTimer_fDelta;
extern const float TWOPI_AutoVanityState;

class AutoVanityState;

class Actor {
public:
    NiAVObject* Get3D(bool abBackOnly) const;   // TESObjectREFR::Get3D (virtual, +0x458 in the game)
    float GetEyeLevel() const;
    void DecRefCount();                         // BSHandleRefObject (at +0x20)
};

class PlayerCamera : public TESCamera {
public:
    bool GetCameraTarget(NiPointer<Actor>& arTarget) const;
    bool ApplyCameraCaster(const NiPoint3& arOrigin, NiPoint3& arPosition, Actor*& arpHitActor, NiPoint3* apHitNormal);
    void CollideAndFadeOutActor(NiPoint3& arPosition, Actor*& arpActor, bool abFade);
};

extern NiPoint3 NiPoint3_ZERO;   // NiPoint3::ZERO
extern Actor* TESObjectREFR_pPlayerRefr;     // the player
extern float fDefaultAutoVanityZoom_G_uValue_str;
extern float fVertibirdAutoVanityZoom_G_uValue_str;

// AutoVanityState::GetTranslation (out of line in the game). Defined here so the compiler sees its body:
// it reads the rotation and passes the translation on to the PlayerCamera.
void AutoVanityState_GetTranslation_NiMatrix3(const TESCameraState* apState, NiPoint3& arTranslation, const NiMatrix3& arRotation)
{
    PlayerCamera* pCamera = static_cast<PlayerCamera*>(apState->camera);
    NiPointer<Actor> spTarget;
    if (!pCamera->GetCameraTarget(spTarget)) {
        arTranslation = NiPoint3_ZERO;
        return;
    }

    NiPointer<NiAVObject> sp3D = spTarget->Get3D(false);
    if (!sp3D)
        return;

    arTranslation = sp3D->worldTranslate;
    arTranslation.z += spTarget->GetEyeLevel();
    const NiPoint3 kOrigin = arTranslation;

    NiPoint3 kOffset = NiPoint3_ZERO;
    if (spTarget == TESObjectREFR_pPlayerRefr)
        kOffset.y -= fDefaultAutoVanityZoom_G_uValue_str;
    else
        kOffset.y -= fVertibirdAutoVanityZoom_G_uValue_str;

    arTranslation.x = kOrigin.x + (arRotation.entry[0].x * kOffset.x + arRotation.entry[1].x * kOffset.y + arRotation.entry[2].x * kOffset.z);
    arTranslation.y = kOrigin.y + (arRotation.entry[0].y * kOffset.x + arRotation.entry[1].y * kOffset.y + arRotation.entry[2].y * kOffset.z);
    arTranslation.z = kOrigin.z + (arRotation.entry[0].z * kOffset.x + arRotation.entry[1].z * kOffset.y + arRotation.entry[2].z * kOffset.z);

    Actor* pHitActor = 0;
    pCamera->ApplyCameraCaster(kOrigin, arTranslation, pHitActor, 0);
    pCamera->CollideAndFadeOutActor(arTranslation, pHitActor, true);
}

class AutoVanityState : public TESCameraState {
public:
    virtual void Update(BSTSmartPointer<TESCameraState>& nextState);

protected:
    void GetTranslation(NiPoint3& arTranslation, const NiMatrix3& arRotation) const { AutoVanityState_GetTranslation_NiMatrix3(this, arTranslation, arRotation); }

    float fAutoVanityRot;   // 0x28
};

// src: PC_PDB_2019 0x141241c90
void AutoVanityState::Update(BSTSmartPointer<TESCameraState>&)
{
    NiQuaternion newRotation;
    GetRotation(newRotation);
    NiMatrix3 newRotMatrix;
    newRotation.ToRotation(newRotMatrix);
    NiPoint3 newPosition;
    GetTranslation(newPosition, newRotMatrix);

    NiPointer<NiNode> spcameraRoot;
    if (camera->GetCameraRoot(spcameraRoot)) {
        spcameraRoot->localRotate = newRotMatrix;
        spcameraRoot->localTranslate = newPosition;

        NiUpdateData update;
        spcameraRoot->Update(update);
    }

    const float fMax = TWOPI_AutoVanityState;
    const float fDelta = appTimer_fDelta * fAutoVanityIncrement_G_uValue_str;
    if (fMax >= 0.0f) {
        fAutoVanityRot -= fDelta;
        if (fAutoVanityRot > fMax)
            fAutoVanityRot = fmodf(fAutoVanityRot, fMax);
        else if (fAutoVanityRot < 0.0f)
            fAutoVanityRot = fmodf(fAutoVanityRot, fMax) + fMax;
    } else {
        fAutoVanityRot -= fDelta;
    }
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
