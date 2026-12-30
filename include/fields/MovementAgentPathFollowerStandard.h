#pragma once
// The members of MovementAgentPathFollowerStandard by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct MovementAgentPathFollowerStandard
{
    char pad00[0x8];
    unsigned int uiRefCount;   // 0x08
    char pad0c[0x4];
    void *pMovementState;   // 0x10
    char pad18[0x40];
    void *PlayIdleState_spIdleData_pPtr;   // 0x58
    int PlayIdleState_eState;   // 0x60
    char pad64[0xc];
    int TurnToAngleState_FaceTarget_eType;   // 0x70
    float TurnToAngleState_FaceTarget_Point_x;   // 0x74
    float TurnToAngleState_FaceTarget_Point_y;   // 0x78
    float TurnToAngleState_FaceTarget_Point_z;   // 0x7c
    float TurnToAngleState_FaceTarget_fAngle;   // 0x80
    float TurnToAngleState_FaceTarget_fAngleToleranceCCW;   // 0x84
    float TurnToAngleState_FaceTarget_fAngleToleranceCW;   // 0x88
    char pad8c[0x14];
    float FollowPathToParameterState_GoalPosition_x;   // 0xa0
    float FollowPathToParameterState_GoalPosition_y;   // 0xa4
    float FollowPathToParameterState_GoalPosition_z;   // 0xa8
    char padac[0x4];
    void *FollowPathToParameterState_pEndReachedFunctor;   // 0xb0
    void *FollowPathToParameterState_spAnimationAtEndParameter_pPtr;   // 0xb8
    float FollowPathToParameterState_fNextNodeSpeed;   // 0xc0
    float FollowPathToParameterState_fNextNodeParameter;   // 0xc4
    bool FollowPathToParameterState_bActorVectorToPathContributing;   // 0xc8
    bool FollowPathToParameterState_bPassedParameterIsGoal;   // 0xc9
    bool FollowPathToParameterState_bNextNodeSpeedNormalized;   // 0xca
    char padcb[0x15];
    float KeepLastDirectionState_LastDirectionEuler_x;   // 0xe0
    float KeepLastDirectionState_LastDirectionEuler_y;   // 0xe4
    float KeepLastDirectionState_LastDirectionEuler_z;   // 0xe8
    char padec[0x4];
    float KeepLastDirectionState_fLastSpeed;   // 0xf0
    char padf4[0x4];
    void *KeepLastDirectionState_pCheckEndReachedFunctor;   // 0xf8
    char pad100[0x8];
    unsigned __int64 ShortcutState_hCastResult_ullData;   // 0x108
    void *ShortcutState_spCastShape_m_pntr;   // 0x110
    float ShortcutState_fNextTraceTime;   // 0x118
    unsigned int ShortcutState_uiCurrentPathNodeIndex;   // 0x11c
    unsigned int ShortcutState_uiCurrentTraceNodeIndex;   // 0x120
    bool ShortcutState_bCanShortcut;   // 0x124
    char pad125[0xb];
    float ParameterReachedFunctor_fParameter;   // 0x130
    char pad134[0xc];
    float GoalReachedFunctor_fPointOnRadiusParameter;   // 0x140
    char pad144[0xc];
    float TweenerOutput_DeltaVector_x;   // 0x150
    float TweenerOutput_DeltaVector_y;   // 0x154
    float TweenerOutput_DeltaVector_z;   // 0x158
    float TweenerOutput_DeltaRotation_x;   // 0x15c
    float TweenerOutput_DeltaRotation_y;   // 0x160
    float TweenerOutput_DeltaRotation_z;   // 0x164
    char pad168[0x8];
    float LastMovementEuler_x;   // 0x170
    float LastMovementEuler_y;   // 0x174
    float LastMovementEuler_z;   // 0x178
    char pad17c[0x4];
    float LastPointOnPath_x;   // 0x180
    float LastPointOnPath_y;   // 0x184
    float LastPointOnPath_z;   // 0x188
    char pad18c[0x4];
    float fLastParameter;   // 0x190
    unsigned int MyID;   // 0x194
    void *pRegisterInterface;   // 0x198
    unsigned int Lock_uiWriterThread;   // 0x1a0
    unsigned int Lock_uiLock;   // 0x1a4
    int eState;   // 0x1a8
    char pad1ac[0x4];
    void *spRequest_pPtr;   // 0x1b0
    void *spPath_pPtr;   // 0x1b8
    void *spStoredIdle_pPtr;   // 0x1c0
    void *spPathDebugGeometry_m_pObject;   // 0x1c8
    void *spCurrentStateDebugGeometry_m_pObject;   // 0x1d0
    void *pCurrentState;   // 0x1d8
    float fPointOnRadiusParameter;   // 0x1e0
    float fNextActionParameter;   // 0x1e4
    float fNextActionSpeed;   // 0x1e8
    unsigned int uiNextNodeWithAction;   // 0x1ec
    unsigned int uiPathWaitForUpdateFrameCount;   // 0x1f0
    int eCannedTurnState;   // 0x1f4
    bool bNextActionNormalized;   // 0x1f8
    char pad1f9[0x7];
};
}
