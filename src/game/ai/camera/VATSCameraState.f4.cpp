// Functions of game/ai/camera/VATSCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "shared/TESCamera.h"
#include "NiAVObject.h"

// @f4 0x1412564b0  game/ai/camera/VATSCameraState.cpp:32
extern const float BSTPoint3_float_BSTPointDefaultOps_float_ZERO[];
struct BSIntrusiveRefCounted {
    unsigned int uiRefCount;
    BSIntrusiveRefCounted() : uiRefCount(0) {}
};
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    bool bInputEventHandlingEnabled;
    BSInputEventUser() : bInputEventHandlingEnabled(true) {}
};
class TESCameraState : public BSIntrusiveRefCounted, public BSInputEventUser {
public:
    TESCamera& rCamera;
    unsigned int uiID;
    TESCameraState(TESCamera& camera, unsigned int id) : rCamera(camera), uiID(id) {}
};
struct CameraCollisionRig { CameraCollisionRig(); void* pData; };
struct CameraPoint3 {
    float x, y, z;
    CameraPoint3() {}
    CameraPoint3(const float* values) : x(values[0]), y(values[1]), z(values[2]) {}
};
struct SpringState {
    float x, y, fSpringConstant;
    SpringState() : x(0), y(0), fSpringConstant(1) {}
};
class VATSCameraState : public TESCameraState {
public:
    CameraCollisionRig CollisionRig;
    CameraPoint3 VATSRotation;
    CameraPoint3 VATSTranslation;
    NiAVObject* pPrevCamLocationObj;
    SpringState CollisionAdjustment;
    VATSCameraState(TESCamera& arCamera, unsigned int auiID);
};
// src: PC_PDB_2019 0x1412564b0
VATSCameraState::VATSCameraState(TESCamera& arCamera, unsigned int auiID)
    : TESCameraState(arCamera, auiID), VATSRotation(BSTPoint3_float_BSTPointDefaultOps_float_ZERO), pPrevCamLocationObj(0) {}

// @f4 0x142bf0340
// src: PC_PDB_2019 0x142ac63b0: fVATSCameraCasterSpringStrength_G. One definition, two functions: its dynamic initializer 0x142ac63b0 and its atexit
// destructor 0x142bf0340.
SettingT<GameSettingCollection> fVATSCameraCasterSpringStrength_G("fVATSCameraCasterSpringStrength", 10.0f);
