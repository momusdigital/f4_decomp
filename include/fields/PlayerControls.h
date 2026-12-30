#pragma once
// The members of PlayerControls by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct PlayerControls
{
    char pad00[0x8];
    unsigned int uiCurrInputTimeCount;   // 0x08
    char pad0c[0x38];
    float Data_MoveInputVec_x;   // 0x44
    float Data_MoveInputVec_y;   // 0x48
    float Data_LookInputVec_x;   // 0x4c
    float Data_LookInputVec_y;   // 0x50
    float Data_LookInputVecNormalized_x;   // 0x54
    float Data_LookInputVecNormalized_y;   // 0x58
    float Data_PrevMoveVec_x;   // 0x5c
    float Data_PrevMoveVec_y;   // 0x60
    float Data_PrevLookVec_x;   // 0x64
    float Data_PrevLookVec_y;   // 0x68
    float Data_RotationSpeedSpring_Position_x;   // 0x6c
    float Data_RotationSpeedSpring_Position_y;   // 0x70
    float Data_RotationSpeedSpring_Position_z;   // 0x74
    float Data_RotationSpeedSpring_Velocity_x;   // 0x78
    float Data_RotationSpeedSpring_Velocity_y;   // 0x7c
    float Data_RotationSpeedSpring_Velocity_z;   // 0x80
    float Data_RotationSpeedSpring_fSpringConstant;   // 0x84
    bool Data_bAutoMove;   // 0x88
    bool Data_bRunning;   // 0x89
    bool Data_bTogglePOV;   // 0x8a
    bool Data_bVanityModeEnabled;   // 0x8b
    bool Data_bCheckHeldStates;   // 0x8c
    bool Data_bSetupHeldStatesForRelease;   // 0x8d
    char pad8e[0x2];
    void *HandlersA_pBuffer;   // 0x90
    unsigned int HandlersA_iAllocSize;   // 0x98
    char pad9c[0x4];
    unsigned int HandlersA_iSize;   // 0xa0
    char pada4[0x4];
    void *HeldStateHandlersA_pBuffer;   // 0xa8
    unsigned int HeldStateHandlersA_iAllocSize;   // 0xb0
    char padb4[0x4];
    unsigned int HeldStateHandlersA_iSize;   // 0xb8
    char padbc[0x104];
    void *ActionInterestedActorA_pBuffer;   // 0x1c0
    unsigned int ActionInterestedActorA_iAllocSize;   // 0x1c8
    char pad1cc[0x4];
    unsigned int ActionInterestedActorA_iSize;   // 0x1d0
    char pad1d4[0x4];
    unsigned int ActorArraySpinLock_OwningThread;   // 0x1d8
    unsigned int ActorArraySpinLock_uiLockCount;   // 0x1dc
    void *pMovementHandler;   // 0x1e0
    void *pLookHandler;   // 0x1e8
    void *pSprintHandler;   // 0x1f0
    void *pReadyWeaponHandler;   // 0x1f8
    void *pAutoMoveHandler;   // 0x200
    void *pToggleRunHandler;   // 0x208
    void *pActivateHandler;   // 0x210
    void *pJumpHandler;   // 0x218
    void *pAttackHandler;   // 0x220
    void *pRunHandler;   // 0x228
    void *pSneakHandler;   // 0x230
    void *pTogglePOVHandler;   // 0x238
    void *pMeleeThrowHandler;   // 0x240
    void *pGrabRotationHandler;   // 0x248
    bool bNotifyingHandlers;   // 0x250
    bool bBlockPlayerInput;   // 0x251
    char pad252[0x2];
    float CameraAutoRotationX;   // 0x254
    float CameraAutoRotationY;   // 0x258
    char pad25c[0x4];
};
}
