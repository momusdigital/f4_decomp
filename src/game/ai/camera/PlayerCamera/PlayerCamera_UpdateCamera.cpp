#define NIPOINT3OPS_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "NiPoint2.h"
#include "hkPlanarPrelude.h"
#include "Actor.h"
#include "shared/HandleManager.h"
#include "shared/InputEvent.h"
#include "AIProcess.h"

class NiQuaternion;
class NiTransform {
public:
    float rotate[3][4];
    NiPoint3 translate;
    float scale;
};
class NiAVObject : public NiRefObject {
public:
    char objectNetFields[0x28 - sizeof(NiRefObject)];
    NiAVObject* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};
class NiNode : public NiAVObject {};

template<class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer&);
    NiPointer& operator=(const NiPointer&);
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
};
template<class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21,5> >&, NiPointer<T>&);
};

class TESCamera;
class TESCameraState;
typedef BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> CameraStatePtr;
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent*);
    virtual void OnKinectEvent(const KinectEvent*);
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent*);
    virtual void OnThumbstickEvent(const ThumbstickEvent*);
    virtual void OnCursorMoveEvent(const CursorMoveEvent*);
    virtual void OnMouseMoveEvent(const MouseMoveEvent*);
    virtual void OnCharacterEvent(const CharacterEvent*);
    virtual void HandleEvent(const ButtonEvent*);
    bool bInputEventHandlingEnabled;
};
struct BSIntrusiveRefCounted { mutable long refCount; };
class TESCameraState : public BSIntrusiveRefCounted, public BSInputEventUser {
public:
    virtual void Begin();
    virtual void End();
    virtual void Update(CameraStatePtr&);
    virtual void GetRotation(NiQuaternion&) const;
    virtual void GetTranslation(NiPoint3&) const;
    virtual void SaveGame(BGSSaveFormBuffer*);
    virtual void LoadGame(BGSLoadFormBuffer*);
    virtual void Revert(BGSLoadFormBuffer*);
    TESCamera* pCamera;
    unsigned state;
};
template<> class BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> {
public:
    TESCameraState* pPtr;
    BSTSmartPointer(const CameraStatePtr&);
    CameraStatePtr& operator=(const CameraStatePtr&);
    explicit BSTSmartPointer(TESCameraState* state) : pPtr(state) {
        if (state) _InterlockedIncrement(&state->refCount);
    }
    ~BSTSmartPointer() {
        if (pPtr && _InterlockedDecrement(&pPtr->refCount) == 0)
            delete pPtr;
    }
};
class ThirdPersonState : public TESCameraState {
public:
    virtual void ProcessWeaponDrawnChange(bool);
    virtual bool GetFreeRotationMode() const;
    virtual void SetFreeRotationMode(bool, bool);
    void UpdateTranslation();
    char transformsAndOffsets[0xe8 - 0x28];
    float fTargetZoomOffset, fCurrentZoomOffset, fTargetYaw, fCurrentYaw;
    float fCameraHeightAdjust, fSavedZoomOffset, fPitchZoomOffset;
};
class DialogueCameraState : public ThirdPersonState {
public:
    void CheckClearData();
};

struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdTag> {};
namespace hknpActivationBehavior { enum Enum { ACTIVATE = 1 }; }
class hknpShape;
class hknpBSWorld : public hkReferencedObject {
public:
    void applyHardKeyFrame(hknpBodyId, const hkVector4f&, const hkQuaternionf&, float);
    void setBodyPosition(hknpBodyId, const hkVector4f&, hknpActivationBehavior::Enum);
};
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern void hknpBSWorld_markForWrite(const hknpBSWorld*);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld*);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld*);
struct WorldLock {
    enum Mode { Read, Write, None };
    hknpBSWorld* world;
    Mode mode;
    WorldLock(hknpBSWorld* p) : mode(Write) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            world = p;
            if (world) hknpBSWorld_markForWrite(world);
        } else {
            world = 0;
            mode = None;
        }
    }
    ~WorldLock() {
        if (world) {
            if (mode == Read) hknpBSWorld_unmarkForRead(world);
            else hknpBSWorld_unmarkForWrite(world);
        }
    }
};
class TESCamera {
public:
    virtual ~TESCamera();
    virtual void SetCameraRoot(NiNode*);
    virtual void SetEnabled(bool);
    virtual void Update();
    NiPoint2 RotationInput;
    NiPoint3 TranslationInput;
    float fZoomInput;
    NiPointer<NiNode> spCameraRoot;
    CameraStatePtr spCurrentState;
    bool bEnabled;
};
class PlayerCamera : public TESCamera {
public:
    enum CameraState { FirstPerson, AutoVanity, Vats, Free, IronSights, Transition, Tween,
                       Animated, ThirdPerson, Furniture, Mount, Bleedout, Dialogue, StateCount };
    void UpdateCamera() throw();  // Q14: the complete update has no unwind frame.
    void UpdateCameraHeading();
protected:
    void StartAutoVanityMode();
public:
    bool IsInState(CameraState state) const {
        return spCurrentState.pPtr && spCurrentState.pPtr == CameraStatesA[state].pPtr;
    }
    char inputAndEventSinks[0x64 - 0x38];
    BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > hCameraTarget;
    char TempReturnStatesA[0xe0 - 0x68];
    CameraStatePtr CameraStatesA[StateCount];
    hknpBodyId CameraBodyId;
    hkRefPtr<hknpShape> spCameraShape;
    hkRefPtr<hknpBSWorld> spPhysicsWorld;
    unsigned hSavedCollidedActor, hCollisionIgnoredReference;
    float fWorldFOV, f1stPersonFOV, fFOVAdjustCurrent, fFOVAdjustTarget, fFOVAdjustPerSec;
    float fFOVAnimatorAdjust, fCollisionDistPercent, fCurPlayerVisible;
    NiPoint3 bufferedCameraPos;
    float fHeading, fTimeInPitchZero, fOriginalPitchToZero;
    unsigned uiFurnitureCollisionGroup;
    bool bAllowAutoVanityMode, bBowZoomedIn, bFreeRotationReady, bCameraPosBuffered;
};
class VATS {
public:
    float GetPlayerUpdateMult() const;
};
extern bool bForceAutoVanityMode_G_uValue_str;
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern float appTimer_fDelta, fBS2HkScaleSC_PlayerCamera, bhkWorld_fPhysicsUpdateTimeS;

// src: PC_PDB_2019 0x141249690
void PlayerCamera::UpdateCamera() throw() {
    if (!bEnabled) return;
    static_cast<DialogueCameraState*>(CameraStatesA[Dialogue].pPtr)->CheckClearData();
    NiPointer<Actor> sptarget;
    bCameraPosBuffered = false;
    if (!BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hCameraTarget, sptarget))
        return;
    if (bForceAutoVanityMode_G_uValue_str && !IsInState(AutoVanity))
        StartAutoVanityMode();
    if (IsInState(AutoVanity) && sptarget.m_pObject->pCurrentProcess)
        sptarget.m_pObject->pCurrentProcess->RandomlyPlaySpecialIdles(sptarget.m_pObject);
    ThirdPersonState* third = static_cast<ThirdPersonState*>(CameraStatesA[ThirdPerson].pPtr);
    float zoom = third->fCurrentZoomOffset;
    float pitchZoom = third->fPitchZoomOffset;
    for (unsigned i = ThirdPerson; i < StateCount; ++i) {
        ThirdPersonState* state = static_cast<ThirdPersonState*>(CameraStatesA[i].pPtr);
        state->fCurrentZoomOffset = zoom;
        state->fPitchZoomOffset = pitchZoom;
        if (i == Furniture) {
            state->SetFreeRotationMode(false, false);
        } else {
            CameraStatePtr current(spCurrentState.pPtr);
            state->SetFreeRotationMode(bFreeRotationReady, current.pPtr == CameraStatesA[i].pPtr);
        }
    }
    if (IsInState(Transition))
        static_cast<ThirdPersonState*>(CameraStatesA[ThirdPerson].pPtr)->UpdateTranslation();
    float seconds = appTimer_fDelta;
    float step = BSTSingletonSDMBase_pinstanceS_VATS->GetPlayerUpdateMult();
    step *= seconds * fFOVAdjustPerSec;
    if (fabsf(step) > fabsf(fFOVAdjustTarget - fFOVAdjustCurrent))
        fFOVAdjustCurrent = fFOVAdjustTarget;
    else
        fFOVAdjustCurrent += step;
    TESCamera::Update();
    UpdateCameraHeading();
    if (spCameraRoot.m_pObject && !IsInState(Tween) && CameraBodyId.isValid()) {
        NiPoint3 bodyTransl = spCameraRoot.m_pObject->m_kWorld.translate;
        if (spPhysicsWorld) {
            WorldLock lock(spPhysicsWorld);
            const float scale = fBS2HkScaleSC_PlayerCamera;
            bodyTransl = bodyTransl * scale;
            hkVector4f position;
            position.m_quad.m128_f32[0] = bodyTransl.x;
            position.m_quad.m128_f32[1] = bodyTransl.y;
            position.m_quad.m128_f32[2] = bodyTransl.z;
            position.m_quad.m128_f32[3] = 0.0f;
            if (bhkWorld_fPhysicsUpdateTimeS > 0)
                spPhysicsWorld->applyHardKeyFrame(CameraBodyId, position, hkQuaternionf::getIdentity(), bhkWorld_fPhysicsUpdateTimeS);
            else
                spPhysicsWorld->setBodyPosition(CameraBodyId, position, hknpActivationBehavior::ACTIVATE);
        }
    }
}
