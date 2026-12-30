#pragma once
// The members of BGSProcedureRangeExecState by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSProcedureRangeExecState
{
    char pad00[0x10];
    void *spWaypointGeometry_m_pObject;   // 0x10
    float CurrentTargetLocation_Location_x;   // 0x18
    float CurrentTargetLocation_Location_y;   // 0x1c
    float CurrentTargetLocation_Location_z;   // 0x20
    char pad24[0x4];
    void *CurrentTargetLocation_pNavMesh;   // 0x28
    void *CurrentTargetLocation_pNavMeshes;   // 0x30
    void *CurrentTargetLocation_spCell_pPtr;   // 0x38
    unsigned short CurrentTargetLocation_usTriangle;   // 0x40
    unsigned char CurrentTargetLocation_uiFlags;   // 0x42
    unsigned char CurrentTargetLocation_uiClientData;   // 0x43
    char pad44[0x4];
    void *ValidWaypoints_pBuffer;   // 0x48
    unsigned int ValidWaypoints_iAllocSize;   // 0x50
    char pad54[0x4];
    unsigned int ValidWaypoints_iSize;   // 0x58
    char pad5c[0x4];
    void *InvalidWaypoints_pBuffer;   // 0x60
    unsigned int InvalidWaypoints_iAllocSize;   // 0x68
    char pad6c[0x4];
    unsigned int InvalidWaypoints_iSize;   // 0x70
    char pad74[0x4];
    float CurrentWaypoint_Position_x;   // 0x78
    float CurrentWaypoint_Position_y;   // 0x7c
    float CurrentWaypoint_Position_z;   // 0x80
    unsigned short CurrentWaypoint_usTriangleIndex;   // 0x84
    char pad86[0x2];
    unsigned int CurrentWaypoint_uiFlags;   // 0x88
    float WarpUtil_PathToStraightLineFailRatio;   // 0x8c
    unsigned short WarpUtil_FailCount;   // 0x90
    unsigned short WarpUtil_FailThreshold;   // 0x92
    unsigned short WarpUtil_FramesToSkip;   // 0x94
    unsigned short WarpUtil_FramesToWaitAfterWarp;   // 0x96
    float fLastWaypointEvalTime;   // 0x98
    unsigned int hActor_iBits;   // 0x9c
    void *spRequest_pPtr;   // 0xa0
    void *spParameters_pPtr;   // 0xa8
    void *spMessageQueue_pPtr;   // 0xb0
    void *spRequestFromLeaderToLocation_pPtr;   // 0xb8
    int eState;   // 0xc0
    int eDestination;   // 0xc4
    void *spSolution_pPtr;   // 0xc8
    int iSpliceStartIndex;   // 0xd0
    int iSpliceEndIndex;   // 0xd4
    float MovementTimer_fTimeStamp;   // 0xd8
    float GoToLeaderCooldown_fTimeStamp;   // 0xdc
    float SideSwitchCooldown_fTimeStamp;   // 0xe0
    float IdleWanderPoint_x;   // 0xe4
    float IdleWanderPoint_y;   // 0xe8
    float IdleWanderPoint_z;   // 0xec
    bool bDoSplice;   // 0xf0
    bool bPreferRightSide;   // 0xf1
    bool RequiresDirectPathFromLeader;   // 0xf2
    bool IsVisible;   // 0xf3
    char padf4[0x4];
    void *spLeaderRef_m_pObject;   // 0xf8
};
}
