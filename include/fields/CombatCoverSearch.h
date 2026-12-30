#pragma once
// The members of CombatCoverSearch by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct CombatCoverSearch
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    unsigned int SearchData_hActor_iBits;   // 0x10
    int SearchData_Flags_Flags;   // 0x14
    float SearchData_OptimalRange_fMinRange;   // 0x18
    float SearchData_OptimalRange_fMaxRange;   // 0x1c
    float SearchData_MaximumRange_fMinRange;   // 0x20
    float SearchData_MaximumRange_fMaxRange;   // 0x24
    float SearchData_fActorRadius;   // 0x28
    float SearchData_fActorHighAttackOffset;   // 0x2c
    float SearchData_fActorLowAttackOffset;   // 0x30
    float SearchData_fActorSpeed;   // 0x34
    unsigned char SearchData_ucActorMinCoverHeight;   // 0x38
    unsigned char SearchData_ucActorVeryLowCoverHeight;   // 0x39
    unsigned char SearchData_ucActorLowCoverHeight;   // 0x3a
    unsigned char SearchData_ucActorLowNarrowCoverHeight;   // 0x3b
    unsigned char SearchData_ucActorMidCoverHeight;   // 0x3c
    unsigned char SearchData_ucActorHighCoverHeight;   // 0x3d
    unsigned char SearchData_ucActorStandCoverHeight;   // 0x3e
    unsigned char SearchData_ucActorCrouchCoverHeight;   // 0x3f
    float SearchData_ActorLocation_x;   // 0x40
    float SearchData_ActorLocation_y;   // 0x44
    float SearchData_ActorLocation_z;   // 0x48
    float SearchData_ThreatLocation_x;   // 0x4c
    float SearchData_ThreatLocation_y;   // 0x50
    float SearchData_ThreatLocation_z;   // 0x54
    float SearchData_ThreatAimLocation_x;   // 0x58
    float SearchData_ThreatAimLocation_y;   // 0x5c
    float SearchData_ThreatAimLocation_z;   // 0x60
    char pad64[0x4];
    void *SearchData_SecondaryThreatArray_pBuffer;   // 0x68
    unsigned int SearchData_SecondaryThreatArray_iAllocSize;   // 0x70
    char pad74[0x4];
    unsigned int SearchData_SecondaryThreatArray_iSize;   // 0x78
    char pad7c[0x4];
    void *SearchData_spAimController_m_pObject;   // 0x80
    void *CoverEdgeArray_pBuffer;   // 0x88
    unsigned int CoverEdgeArray_iAllocSize;   // 0x90
    char pad94[0x4];
    unsigned int CoverEdgeArray_iSize;   // 0x98
    char pad9c[0x4];
    void *CoverEdgeSegmentArray_pBuffer;   // 0xa0
    unsigned int CoverEdgeSegmentArray_iAllocSize;   // 0xa8
    char padac[0x4];
    unsigned int CoverEdgeSegmentArray_iSize;   // 0xb0
    char padb4[0x4];
    void *CoverEdgeLocationArray_pBuffer;   // 0xb8
    unsigned int CoverEdgeLocationArray_iAllocSize;   // 0xc0
    char padc4[0x4];
    unsigned int CoverEdgeLocationArray_iSize;   // 0xc8
    char padcc[0x10];
    unsigned int CoverKeySet_uiSize;   // 0xdc
    unsigned int CoverKeySet_uiFree;   // 0xe0
    unsigned int CoverKeySet_uiLastFree;   // 0xe4
    void *CoverKeySet_pTerminator;   // 0xe8
    char padf0[0x8];
    void *CoverKeySet_pTable;   // 0xf8
    char pad100[0xc];
    unsigned int CoverLocationKeySet_uiSize;   // 0x10c
    unsigned int CoverLocationKeySet_uiFree;   // 0x110
    unsigned int CoverLocationKeySet_uiLastFree;   // 0x114
    void *CoverLocationKeySet_pTerminator;   // 0x118
    char pad120[0x8];
    void *CoverLocationKeySet_pTable;   // 0x128
    void *pCoverSearchResult;   // 0x130
    void *pRequest;   // 0x138
    void *spSearchArea_m_pObject;   // 0x140
    int eResult;   // 0x148
    float CoverLocation_x;   // 0x14c
    float CoverLocation_y;   // 0x150
    float CoverLocation_z;   // 0x154
    float CurrentLocation_x;   // 0x158
    float CurrentLocation_y;   // 0x15c
    float CurrentLocation_z;   // 0x160
    float fCurrentDistance;   // 0x164
    float fCurrentCoverOffset;   // 0x168
    unsigned int ResultLock_OwningThread;   // 0x16c
    unsigned int ResultLock_uiLockCount;   // 0x170
    char pad174[0x4];
};
}
