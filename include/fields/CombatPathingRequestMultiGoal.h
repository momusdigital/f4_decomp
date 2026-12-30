#pragma once
// The members of CombatPathingRequestMultiGoal by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct CombatPathingRequestMultiGoal
{
    char pad00[0x8];
    unsigned int uiRefCount;   // 0x08
    char pad0c[0x4];
    float Start_Location_Location_x;   // 0x10
    float Start_Location_Location_y;   // 0x14
    float Start_Location_Location_z;   // 0x18
    char pad1c[0x4];
    void *Start_Location_pNavMesh;   // 0x20
    void *Start_Location_pNavMeshes;   // 0x28
    void *Start_Location_spCell_pPtr;   // 0x30
    unsigned short Start_Location_usTriangle;   // 0x38
    unsigned char Start_Location_uiFlags;   // 0x3a
    unsigned char Start_Location_uiClientData;   // 0x3b
    char pad3c[0x4];
    float Start_Tangent;   // 0x40
    char pad44[0x4];
    float Goal_TargetPoint_x;   // 0x48
    float Goal_TargetPoint_y;   // 0x4c
    float Goal_TargetPoint_z;   // 0x50
    float Goal_fTargetAngleTolerance;   // 0x54
    float Goal_Location_Location_x;   // 0x58
    float Goal_Location_Location_y;   // 0x5c
    float Goal_Location_Location_z;   // 0x60
    char pad64[0x4];
    void *Goal_Location_pNavMesh;   // 0x68
    void *Goal_Location_pNavMeshes;   // 0x70
    void *Goal_Location_spCell_pPtr;   // 0x78
    unsigned short Goal_Location_usTriangle;   // 0x80
    unsigned char Goal_Location_uiFlags;   // 0x82
    unsigned char Goal_Location_uiClientData;   // 0x83
    char pad84[0x4];
    float Goal_fZDelta;   // 0x88
    float Goal_fGoalRadius;   // 0x8c
    float Goal_fNormalizedSpeedAtGoal;   // 0x90
    char pad94[0x4];
    void *Restrictions_spAvoidNodeArray_m_pObject;   // 0x98
    float Restrictions_AreaRestrictions_Center_x;   // 0xa0
    float Restrictions_AreaRestrictions_Center_y;   // 0xa4
    float Restrictions_AreaRestrictions_Center_z;   // 0xa8
    float Restrictions_AreaRestrictions_fRadius;   // 0xac
    float SearchParameters_fPreferredCostFactor;   // 0xb0
    float SearchParameters_fTangentSmoothingFactor;   // 0xb4
    unsigned short SearchParameters_uiRetryCount;   // 0xb8
    unsigned short SearchParameters_uiFlags;   // 0xba
    char padbc[0x4];
    float ActorAttributes_fRadius;   // 0xc0
    float ActorAttributes_fHeight;   // 0xc4
    float ActorAttributes_fFloatHeight;   // 0xc8
    char padcc[0x4];
    void *ActorAttributes_spLockData_pPtr;   // 0xd0
    unsigned int ActorAttributes_uiData;   // 0xd8
    unsigned char ActorAttributes_ucTraversalFlags;   // 0xdc
    char paddd[0x13];
    unsigned int ActorAvoidanceParameters_Actors_iSize;   // 0xf0
    char padf4[0x4];
    unsigned int ActorAvoidanceParameters_uiFlags;   // 0xf8
    char padfc[0x4];
    void *spDefaultParameters_pPtr;   // 0x100
    int MeanderSettings_eType;   // 0x108
    float MeanderSettings_AmplitudeRange_x;   // 0x10c
    float MeanderSettings_AmplitudeRange_y;   // 0x110
    float MeanderSettings_WavelengthRange_x;   // 0x114
    float MeanderSettings_WavelengthRange_y;   // 0x118
    char pad11c[0x4];
    void *OptionalStartArray_pBuffer;   // 0x120
    unsigned int OptionalStartArray_iAllocSize;   // 0x128
    char pad12c[0x4];
    unsigned int OptionalStartArray_iSize;   // 0x130
    char pad134[0x4];
    bool bShouldMotionCorrectStartIdle;   // 0x138
    bool bRequiresPathStartIdle;   // 0x139
    bool bDisablePathEndIdle;   // 0x13a
    char pad13b[0x5];
    unsigned int hActor_iBits;   // 0x140
    int Flags_Flags;   // 0x144
    float fTargetHeight;   // 0x148
    float fSearchRadius;   // 0x14c
    float fSearchDistance;   // 0x150
    char pad154[0x4];
    void *spSearchArea_m_pObject;   // 0x158
    void *spUpdatingPath_pPtr;   // 0x160
    void *GoalArray_pBuffer;   // 0x168
    unsigned int GoalArray_iAllocSize;   // 0x170
    char pad174[0x4];
    unsigned int GoalArray_iSize;   // 0x178
    char pad17c[0x4];
    void *GoalLocationArray_pBuffer;   // 0x180
    unsigned int GoalLocationArray_iAllocSize;   // 0x188
    char pad18c[0x4];
    unsigned int GoalLocationArray_iSize;   // 0x190
    char pad194[0x4];
    unsigned int uiChosenGoal;   // 0x198
    char pad19c[0x4];
};
}
