#pragma once
// The members of CombatGroup by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct CombatGroup
{
    unsigned int uiGroupID;   // 0x00
    unsigned int uiGroupNum;   // 0x04
    void *TargetArray_pBuffer;   // 0x08
    unsigned int TargetArray_iAllocSize;   // 0x10
    char pad14[0x4];
    unsigned int TargetArray_iSize;   // 0x18
    char pad1c[0x4];
    void *MemberArray_pBuffer;   // 0x20
    unsigned int MemberArray_iAllocSize;   // 0x28
    char pad2c[0x4];
    unsigned int MemberArray_iSize;   // 0x30
    char pad34[0x4];
    void *spDetectionListener_m_pObject;   // 0x38
    void *ClusterArray_pBuffer;   // 0x40
    unsigned int ClusterArray_iAllocSize;   // 0x48
    char pad4c[0x4];
    unsigned int ClusterArray_iSize;   // 0x50
    char pad54[0x4];
    float CombatStrengthTimer_fStartTime;   // 0x58
    float CombatStrengthTimer_fTargetTime;   // 0x5c
    float UpdateTimer_fStartTime;   // 0x60
    float UpdateTimer_fTargetTime;   // 0x64
    float CombatMusicUpdateTimer_fStartTime;   // 0x68
    float CombatMusicUpdateTimer_fTargetTime;   // 0x6c
    float StealthPointUpdateTimer_fStartTime;   // 0x70
    float StealthPointUpdateTimer_fTargetTime;   // 0x74
    void *pCombatBlackboard;   // 0x78
    float fMemberTotalHealth;   // 0x80
    float fMemberWeightedDPS;   // 0x84
    float fMemberCombatStrength;   // 0x88
    float fTargetTotalHealth;   // 0x8c
    float fTargetWeightedDPS;   // 0x90
    float fTargetCombatStrength;   // 0x94
    unsigned int uiSearchCount;   // 0x98
    char pad9c[0x4];
    void *spPathingLOSGridMap_pPtr;   // 0xa0
    float SearchUpdateTimer_fStartTime;   // 0xa8
    float SearchUpdateTimer_fTargetTime;   // 0xac
    float SearchAreaUpdateTimer_fStartTime;   // 0xb0
    float SearchAreaUpdateTimer_fTargetTime;   // 0xb4
    float fSearchStartedTimeStamp_fTimeStamp;   // 0xb8
    unsigned int hSearchingMember_iBits;   // 0xbc
    float SearchCenter_Point_x;   // 0xc0
    float SearchCenter_Point_y;   // 0xc4
    float SearchCenter_Point_z;   // 0xc8
    char padcc[0x4];
    void *SearchCenter_pSpace;   // 0xd0
    float fSearchRadius;   // 0xd8
    char paddc[0x4];
    void *SearchLocations_pBuffer;   // 0xe0
    unsigned int SearchLocations_iAllocSize;   // 0xe8
    char padec[0x4];
    unsigned int SearchLocations_iSize;   // 0xf0
    char padf4[0x4];
    void *SearchTeleportDoors_pBuffer;   // 0xf8
    unsigned int SearchTeleportDoors_iAllocSize;   // 0x100
    char pad104[0x4];
    unsigned int SearchTeleportDoors_iSize;   // 0x108
    char pad10c[0x4];
    unsigned int uiInitializedMemberCount;   // 0x110
    unsigned int uiFleeingMemberCount;   // 0x114
    unsigned int uiNonFleeingMemberCount;   // 0x118
    char cCombatMusicState;   // 0x11c
    char pad11d[0x3];
    unsigned int Lock_uiWriterThread;   // 0x120
    unsigned int Lock_uiLock;   // 0x124
};
}
