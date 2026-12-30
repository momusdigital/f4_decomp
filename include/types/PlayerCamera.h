// PlayerCamera: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "Actor.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSingletonSDM.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"
#include "hknpCollisionTypes.h"
#include "types/BSInputEventReceiver.h"
#include "types/TESCamera.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSFixedString;
struct IdleInputEvent;
class InputEvent;
class NiAVObject;
class NiNode;
class NiPoint2;
class NiPoint3;
class NiQuaternion;
class OtherEventEnabledEvent;
class TESCameraState;
class TESObjectCELL;
class TESObjectREFR;
class UserEventEnabledEvent;

class PlayerCamera : public TESCamera, public BSInputEventReceiver, public BSTSingletonSDM<PlayerCamera,BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<IdleInputEvent>, public BSTEventSink<UserEventEnabledEvent>, public BSTEventSink<OtherEventEnabledEvent>
{
public:
    virtual ~PlayerCamera();
    virtual void SetCameraRoot(NiNode *);
    void UpdateCamera();
    void UpdateFreeCamera();
    virtual void PerformInputProcessing(const InputEvent *);
    virtual void SetEnabled(bool);
    virtual int ProcessEvent(const OtherEventEnabledEvent &, BSTEventSource<OtherEventEnabledEvent> *);
    virtual int ProcessEvent(const UserEventEnabledEvent &, BSTEventSource<UserEventEnabledEvent> *);
    virtual int ProcessEvent(const IdleInputEvent &, BSTEventSource<IdleInputEvent> *);
    bool GetCameraPosition(NiPoint3 &, bool);
    void Get1stPersonCameraPosition(NiPoint3 &);
    void Get1stPersonGeometryOffset(NiPoint3 &) const;
    float Get3rdPersonCameraEyeHeight();
    void UpdateCameraHeading();
    bool QIsIn1stPerson() const;
    void Force1stPerson();
    void Clear1stPersonCamera3D();
    void SetSittingRotation(float);
    void SetSittingRotationPitch(float, float);
    bool GetIsIn3rdPerson() const;
    void StartTempForced3rdPerson();
    void StopTempForced3rdPerson();
    void Set3rdPerson();
    void Force3rdPerson();
    void Init3rdPersonCamera3D(NiAVObject &);
    bool QFreeRotationMode() const;
    void Get3rdPersonShoulderOffset(NiPoint3 &, bool);
    void Get3rdPersonRootOffset(NiPoint3 &);
    void ModFreeRotation(const NiPoint2 &);
    bool IsCameraDrivingLooking() const;
    NiAVObject *GetCameraNode() const;
    void SetAllowAutoVanityMode(bool);
    void StartPipboyMode(bool);
    void StopPipboyMode();
    bool IsInVATSState() const;
    void StartVATSMode();
    void SetSpecialCameraPosition(const NiPoint3 &);
    void SetSpecialCameraRotation(float, float, float);
    bool GetVATSReturnsTo1stPerson();
    void StartPlayerDeathCamera();
    void StartDialogueMode(bool);
    void StopDialogueMode(bool);
    bool QIsInTrailerCameraMode() const;
    bool IsInFurnitureMode() const;
    void StartFurnitureMode(const TESObjectREFR *);
    void StopFurnitureMode(bool);
    void StartTweenMenuMode();
    void StopTweenMenuMode();
    void StopTweenMenuModeForced();
    void StartMountMode(const NiPointer<Actor> &);
    void StopMountMode();
    void StartBleedoutMode();
    void StopBleedoutMode(bool);
    void StartAnimatedMode(const BSFixedString &, bool);
    void StopAnimatedMode();
    void GetDialogueCameraPrimary(NiPointer<TESObjectREFR> &);
    void SetDialogueCameraAllow1stP(bool);
    NiQuaternion ApplyCameraShake(const NiQuaternion &);
    bool ApplyCameraCaster(const NiPoint3 &, NiPoint3 &, Actor *&, NiPoint3 *);
    void CollideAndFadeOutActor(NiPoint3 &, Actor *&, bool);
    void MovePhysicsBodyToWorld(TESObjectCELL *, TESObjectCELL *);
    void UpdateCameraRigidBodyPos();
    float GetDefaultFOV() const;
    float QWorldFOV() const;
    float GetAdjustedWorldFOV() const;
    void SetWorldFOV(float);
    float GetAdjusted1stPersonFOV() const;
    void ResetFOVToDefaults();
    void SetFOVAdjust(float, float);
    bool GetCameraTarget(NiPointer<Actor> &) const;
    void SetCameraTarget(Actor *);
    bool CanActivateObjects() const;
    void UpdateTargetLooking();
    void ProcessWeaponDrawnChange(bool);
    void SetCameraOverride(bool);
    void SaveGame(BGSSaveFormBuffer *);
    void LoadGame(BGSLoadFormBuffer *);
    void Revert(BGSLoadFormBuffer *);
    bool AllowCharacterRotation() const;
    static unsigned int SetReferenceCollisionGroupToCamera(TESObjectREFR &);
    static void RestoreReferenceCollisionGroup(TESObjectREFR &, unsigned int);
    void StartAutoVanityMode();
    const TESCameraState *QCameraState(unsigned int) const;
    TESCameraState *QCameraState(unsigned int);
    bool QCameraEquals(unsigned int) const;
    TESCameraState *PushState(int);
    TESCameraState *PopState();

    __declspec(align(4)) uint8_t hCameraTarget[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x64
    __declspec(align(8)) uint8_t TempReturnStatesA[0x78];   // BSTSmallArray<BSTSmartPointer<TESCameraState,BSTSmartPointerIntrusiveRefCount>,13>, 0x68
    __declspec(align(8)) uint8_t CameraStatesA[0x68];   // BSTSmartPointer<TESCameraState,BSTSmartPointerIntrusiveRefCount>[104], 0xe0
    hknpBodyId CameraBodyId;   // 0x148
    __declspec(align(8)) uint8_t spCameraShape[0x8];   // hkRefPtr<hknpShape>, 0x150
    __declspec(align(8)) uint8_t spPhysicsWorld[0x8];   // hkRefPtr<hknpBSWorld>, 0x158
    __declspec(align(4)) uint8_t hSavedCollidedActor[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x160
    __declspec(align(4)) uint8_t hCollisionIgnoredReference[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x164
    float fWorldFOV;   // 0x168
    float f1stPersonFOV;   // 0x16c
    float fFOVAdjustCurrent;   // 0x170
    float fFOVAdjustTarget;   // 0x174
    float fFOVAdjustPerSec;   // 0x178
    float fFOVAnimatorAdjust;   // 0x17c
    float fCollisionDistPercent;   // 0x180
    float fCurPlayerVisible;   // 0x184
    NiPoint3 bufferedCameraPos;   // 0x188
    float fHeading;   // 0x194
    float fTimeInPitchZero;   // 0x198
    float fOriginalPitchToZero;   // 0x19c
    unsigned int uiFurnitureCollisionGroup;   // 0x1a0
    bool bAllowAutoVanityMode;   // 0x1a4
    bool bBowZoomedIn;   // 0x1a5
    bool bFreeRotationReady;   // 0x1a6
    bool bCameraPosBuffered;   // 0x1a7
    bool bZeroOutPitch;   // 0x1a8
    bool bAdjustFOV;   // 0x1a9
    bool bTrailerCameraMode;   // 0x1aa
    bool bPipboyMode;   // 0x1ab
    bool bSavedFadeOutCloseActors;   // 0x1ac
};   // 0x1b0
