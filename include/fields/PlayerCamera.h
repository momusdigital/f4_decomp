#pragma once
// The members of PlayerCamera by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct PlayerCamera
{
    char pad00[0x8];
    float RotationInput_x;   // 0x08
    float RotationInput_y;   // 0x0c
    float TranslationInput_x;   // 0x10
    float TranslationInput_y;   // 0x14
    float TranslationInput_z;   // 0x18
    float fZoomInput;   // 0x1c
    void *spCameraRoot_m_pObject;   // 0x20
    void *spCurrentState_pPtr;   // 0x28
    bool bEnabled;   // 0x30
    char pad31[0xf];
    unsigned int uiCurrInputTimeCount;   // 0x40
    char pad44[0x20];
    unsigned int hCameraTarget_iBits;   // 0x64
    char pad68[0x70];
    unsigned int TempReturnStatesA_iSize;   // 0xd8
    char paddc[0x6c];
    unsigned int CameraBodyId_m_value;   // 0x148
    char pad14c[0x4];
    void *spCameraShape_m_pntr;   // 0x150
    void *spPhysicsWorld_m_pntr;   // 0x158
    unsigned int hSavedCollidedActor_iBits;   // 0x160
    unsigned int hCollisionIgnoredReference_iBits;   // 0x164
    float fWorldFOV;   // 0x168
    float f1stPersonFOV;   // 0x16c
    float fFOVAdjustCurrent;   // 0x170
    float fFOVAdjustTarget;   // 0x174
    float fFOVAdjustPerSec;   // 0x178
    float fFOVAnimatorAdjust;   // 0x17c
    float fCollisionDistPercent;   // 0x180
    float fCurPlayerVisible;   // 0x184
    float bufferedCameraPos_x;   // 0x188
    float bufferedCameraPos_y;   // 0x18c
    float bufferedCameraPos_z;   // 0x190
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
    char pad1ad[0x3];
};
}
