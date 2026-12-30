// Functions of game/ai/camera/FurnitureCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "Setting.h"
#include "shared/TESCamera.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"

// @f4 0x141246100  game/ai/camera/FurnitureCameraState.cpp:45
class Actor;

enum SIT_SLEEP_STATE { kNotSittingOrSleeping = 0 };

class ActorState {
public:
    SIT_SLEEP_STATE GetSitSleepState() const { return vtable->DoGetSitSleepState(this); }

private:
    struct VTable {
        void (*precedingMethods[36])();
        SIT_SLEEP_STATE (*DoGetSitSleepState)(const ActorState*);
    };
    const VTable* vtable;
};



class Actor {
public:
    float GetHeading() const { return vtable->GetHeading(this); }
    SIT_SLEEP_STATE GetSitSleepState() const { return actorState.GetSitSleepState(); }
    void SetLooking(float heading);
    void DecRefCount() { handleRefObject.DecRefCount(); }

private:
    struct VTable {
        void (*precedingMethods[199])();
        float (*GetHeading)(const Actor*);
    };
    const VTable* vtable;
    char beforeHandleRefObject[0x20 - sizeof(void*)];
    BSHandleRefObject handleRefObject;
    char beforeActorState[0x128 - 0x20 - sizeof(BSHandleRefObject)];
    ActorState actorState;
};

template <class T> class NiPointer {
public:
    NiPointer() : ptr(0) {}
    ~NiPointer() { if (ptr) ptr->DecRefCount(); }
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

class PlayerCamera : public TESCamera {
public:
    bool GetCameraTarget(NiPointer<Actor>& target) const;
    bool GetAllowAutoVanityMode() const { return allowAutoVanityMode; }
    void SetAllowAutoVanityMode(bool allowed);

private:
    char beforeAllowAutoVanityMode[0x1a4 - sizeof(TESCamera)];
    bool allowAutoVanityMode;
};

class TESCameraState {
public:
    virtual ~TESCameraState();

protected:
    char beforeCamera[0x18 - sizeof(void*)];
    TESCamera* camera;
};

class ThirdPersonState : public TESCameraState {
protected:
    float GetTargetYawHelper(NiPointer<Actor>& target);

    char beforePitch[0xe8 - sizeof(TESCameraState)];
    float fCurrentPitch;
    float fTargetPitch;
    float fCurrentYaw;
    float fTargetYaw;
    char remainingThirdPersonData[0x138 - 0xf8];
};

class FurnitureCameraState : public ThirdPersonState {
public:
    virtual void Begin();

private:
    float fOrigSittingHeading;
    NiPoint3 FocusTranslate;
    float fZoom;
    float fPitch;
    float fYaw;
    bool bIgnoreFurnitureEnterStop;
    bool bUseCurrentHeading;
    bool bPrevAllowAutoVanity;
};

// src: PC_PDB_2019 0x141246100
void FurnitureCameraState::Begin()
{
    NiPointer<Actor> sptarget;
    if (static_cast<PlayerCamera*>(camera)->GetCameraTarget(sptarget) &&
        sptarget->GetSitSleepState() == kNotSittingOrSleeping) {
        fOrigSittingHeading = sptarget->GetHeading();
    }
    bPrevAllowAutoVanity = static_cast<PlayerCamera*>(camera)->GetAllowAutoVanityMode();
    static_cast<PlayerCamera*>(camera)->SetAllowAutoVanityMode(false);
    if (sptarget.get())
        sptarget->SetLooking(0.0f);

    const float targetYaw = GetTargetYawHelper(sptarget);
    fCurrentPitch = fTargetPitch;
    fCurrentYaw = fTargetYaw = targetYaw;
}

// @f4 0x142beedb0
// src: PC_PDB_2019 0x142ac39e0: fFurnitureCameraAngle_G. One definition, two functions: its dynamic initializer 0x142ac39e0 and its atexit
// destructor 0x142beedb0.
SettingT<INISettingCollection> fFurnitureCameraAngle_G("fFurnitureCameraAngle:Camera", 0.3926991f);

// @f4 0x142beedf0
// src: PC_PDB_2019 0x142ac3a50: fFurnitureCameraZoom_G. One definition, two functions: its dynamic initializer 0x142ac3a50 and its atexit
// destructor 0x142beedf0.
SettingT<INISettingCollection> fFurnitureCameraZoom_G("fFurnitureCameraZoom:Camera", 250.0f);

// @f4 0x142beee30
// src: PC_PDB_2019 0x142ac3b20: fWorkbenchCameraPitch_G. One definition, two functions: its dynamic initializer 0x142ac3b20 and its atexit
// destructor 0x142beee30.
SettingT<INISettingCollection> fWorkbenchCameraPitch_G("fWorkbenchCameraPitch:Camera", 0.5f);

// @f4 0x142beee70
// src: PC_PDB_2019 0x142ac3b90: fWorkbenchCameraTranslateX_G. One definition, two functions: its dynamic initializer 0x142ac3b90 and its atexit
// destructor 0x142beee70.
SettingT<INISettingCollection> fWorkbenchCameraTranslateX_G("fWorkbenchCameraTranslateX:Camera", 0.0f);

// @f4 0x142beeeb0
// src: PC_PDB_2019 0x142ac3c00: fWorkbenchCameraTranslateY_G. One definition, two functions: its dynamic initializer 0x142ac3c00 and its atexit
// destructor 0x142beeeb0.
SettingT<INISettingCollection> fWorkbenchCameraTranslateY_G("fWorkbenchCameraTranslateY:Camera", 50.0f);

// @f4 0x142beeef0
// src: PC_PDB_2019 0x142ac3c70: fWorkbenchCameraTranslateZ_G. One definition, two functions: its dynamic initializer 0x142ac3c70 and its atexit
// destructor 0x142beeef0.
SettingT<INISettingCollection> fWorkbenchCameraTranslateZ_G("fWorkbenchCameraTranslateZ:Camera", -50.0f);

// @f4 0x142beef30
// src: PC_PDB_2019 0x142ac3ce0: fWorkbenchCameraYaw_G. One definition, two functions: its dynamic initializer 0x142ac3ce0 and its atexit
// destructor 0x142beef30.
SettingT<INISettingCollection> fWorkbenchCameraYaw_G("fWorkbenchCameraYaw:Camera", -1.0f);

// @f4 0x142beef70
// src: PC_PDB_2019 0x142ac3d50: fWorkbenchCameraZoom_G. One definition, two functions: its dynamic initializer 0x142ac3d50 and its atexit
// destructor 0x142beef70.
SettingT<INISettingCollection> fWorkbenchCameraZoom_G("fWorkbenchCameraZoom:Camera", 100.0f);
