#pragma once
// The members of FurnitureCameraState by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct FurnitureCameraState
{
    char pad00[0x8];
    bool InputEventHandlingEnabled;   // 0x08
    char pad09[0x7];
    unsigned int uiRefCount;   // 0x10
    char pad14[0x4];
    void *rCamera;   // 0x18
    unsigned int uiID;   // 0x20
    char pad24[0x4];
    float Rotation_m_fW;   // 0x28
    float Rotation_m_fX;   // 0x2c
    float Rotation_m_fY;   // 0x30
    float Rotation_m_fZ;   // 0x34
    float AnimationRotation_m_fW;   // 0x38
    float AnimationRotation_m_fX;   // 0x3c
    float AnimationRotation_m_fY;   // 0x40
    float AnimationRotation_m_fZ;   // 0x44
    float Translation_x;   // 0x48
    float Translation_y;   // 0x4c
    float Translation_z;   // 0x50
    float PreCollisionTranslation_x;   // 0x54
    float PreCollisionTranslation_y;   // 0x58
    float PreCollisionTranslation_z;   // 0x5c
    float TargetShoulderOffset_x;   // 0x60
    float TargetShoulderOffset_y;   // 0x64
    float TargetShoulderOffset_z;   // 0x68
    float CurrentShoulderOffset_x;   // 0x6c
    float CurrentShoulderOffset_y;   // 0x70
    float CurrentShoulderOffset_z;   // 0x74
    float AnimationTranslation_x;   // 0x78
    float AnimationTranslation_y;   // 0x7c
    float AnimationTranslation_z;   // 0x80
    float LastTranslation_x;   // 0x84
    float LastTranslation_y;   // 0x88
    float LastTranslation_z;   // 0x8c
    float RootOffset_x;   // 0x90
    float RootOffset_y;   // 0x94
    float RootOffset_z;   // 0x98
    float SideOffsetCollisionBlend_x;   // 0x9c
    float SideOffsetCollisionBlend_y;   // 0xa0
    float SideOffsetCollisionBlend_z;   // 0xa4
    float NearestHit_x;   // 0xa8
    float NearestHit_y;   // 0xac
    float NearestHit_z;   // 0xb0
    float NearestHitDir_x;   // 0xb4
    float NearestHitDir_y;   // 0xb8
    float NearestHitDir_z;   // 0xbc
    float FreeRotation_x;   // 0xc0
    float FreeRotation_y;   // 0xc4
    void *AnimatedBoneName_pData;   // 0xc8
    void *p3rdPersonCameraObj;   // 0xd0
    void *p3rdPersonFOVControl;   // 0xd8
    void *spAnimatedBone_m_pObject;   // 0xe0
    float fTargetZoomOffset;   // 0xe8
    float fCurrentZoomOffset;   // 0xec
    float fTargetYaw;   // 0xf0
    float fCurrentYaw;   // 0xf4
    float fCameraHeightAdjust;   // 0xf8
    float fSavedZoomOffset;   // 0xfc
    float fPitchZoomOffset;   // 0x100
    float fZoomChange;   // 0x104
    float _StartTogglePOVFreeRot_x;   // 0x108
    float _StartTogglePOVFreeRot_y;   // 0x10c
    float fCollisionRecoveryFactor;   // 0x110
    float fSavedCollisionPercent;   // 0x114
    float fAnimationBlend;   // 0x118
    float fAnimationBlendDirection;   // 0x11c
    float fSearchDistanceBlend;   // 0x120
    float fSearchLastCameraYaw;   // 0x124
    bool bFreeRotationEnabled;   // 0x128
    bool bZoomingInto1st;   // 0x129
    bool bShow3rdPersonModel;   // 0x12a
    bool bPreserveRotation;   // 0x12b
    bool bAnimatorMode;   // 0x12c
    bool bApplyOffsets;   // 0x12d
    bool bTogglePOVPressRegistered;   // 0x12e
    bool bWasUsingScreenSpaceLastFrame;   // 0x12f
    bool bIronSights;   // 0x130
    char pad131[0x7];
    float fOrigSittingHeading;   // 0x138
    float FocusTranslate_x;   // 0x13c
    float FocusTranslate_y;   // 0x140
    float FocusTranslate_z;   // 0x144
    float fZoom;   // 0x148
    float fPitch;   // 0x14c
    float fYaw;   // 0x150
    bool bIgnoreFurnitureEnterStop;   // 0x154
    bool bUseCurrentHeading;   // 0x155
    bool bPrevAllowAutoVanity;   // 0x156
    char pad157[0x1];
};
}
