#pragma once
// The members of CombatManager by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct CombatManager
{
    char pad00[0x10];
    void *CombatGroups_m_pBase;   // 0x10
    unsigned short CombatGroups_m_usMaxSize;   // 0x18
    unsigned short CombatGroups_m_usSize;   // 0x1a
    unsigned short CombatGroups_m_usESize;   // 0x1c
    unsigned short CombatGroups_m_usGrowBy;   // 0x1e
    void *pLocalActorTargetingMap;   // 0x20
    void *pCombatBlackboard;   // 0x28
    unsigned int CombatGroupLock_uiWriterThread;   // 0x30
    unsigned int CombatGroupLock_uiLock;   // 0x34
    unsigned int LocalActorLock_uiWriterThread;   // 0x38
    unsigned int LocalActorLock_uiLock;   // 0x3c
    float fCombatMusicStartedTimeStamp_fTimeStamp;   // 0x40
    float CombatMusicStopTimer_fStartTime;   // 0x44
    float CombatMusicStopTimer_fTargetTime;   // 0x48
    float CombatMusicUpdateTimer_fStartTime;   // 0x4c
    float CombatMusicUpdateTimer_fTargetTime;   // 0x50
    unsigned int uiCombatantCount;   // 0x54
    unsigned int uiNextGroupID;   // 0x58
    char pad5c[0x4];
};
}
