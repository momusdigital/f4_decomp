#pragma once
// The members of CombatController by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct CombatController
{
    char pad00[0xc];
    unsigned int Map_uiSize;   // 0x0c
    unsigned int Map_uiFree;   // 0x10
    unsigned int Map_uiLastFree;   // 0x14
    void *Map_pTerminator;   // 0x18
    char pad20[0x8];
    void *Map_pTable;   // 0x28
    unsigned int Lock_OwningThread;   // 0x30
    unsigned int Lock_uiLockCount;   // 0x34
    unsigned int uiRegisteredEvents;   // 0x38
    unsigned int uiModifiedCount;   // 0x3c
    void *pCombatGroup;   // 0x40
    void *pCombatState;   // 0x48
    void *pCombatInventory;   // 0x50
    void *pCombatBlackboard;   // 0x58
    void *pBehaviorController;   // 0x60
    unsigned int hAttacker_iBits;   // 0x68
    unsigned int hTarget_iBits;   // 0x6c
    unsigned int hLastTarget_iBits;   // 0x70
    int eCurrentStance;   // 0x74
    int eDesiredStance;   // 0x78
    char pad7c[0x4];
    void *pCurrentCombatStyle;   // 0x80
    float UpdateTimer_fStartTime;   // 0x88
    float UpdateTimer_fTargetTime;   // 0x8c
    float fLowMovementDelta;   // 0x90
    char pad94[0x4];
    void *AimControllerArray_pBuffer;   // 0x98
    unsigned int AimControllerArray_iAllocSize;   // 0xa0
    char pada4[0x4];
    unsigned int AimControllerArray_iSize;   // 0xa8
    char padac[0x4];
    void *pActiveAimController;   // 0xb0
    void *pCurrentAimController;   // 0xb8
    void *ViewControllerArray_pBuffer;   // 0xc0
    unsigned int ViewControllerArray_iAllocSize;   // 0xc8
    char padcc[0x4];
    unsigned int ViewControllerArray_iSize;   // 0xd0
    char padd4[0x4];
    void *pActiveViewController;   // 0xd8
    void *CombatAreaArray_pBuffer;   // 0xe0
    unsigned int CombatAreaArray_iAllocSize;   // 0xe8
    char padec[0x4];
    unsigned int CombatAreaArray_iSize;   // 0xf0
    char padf4[0x4];
    void *pActiveCombatArea;   // 0xf8
    void *TargetSelectorArray_pBuffer;   // 0x100
    unsigned int TargetSelectorArray_iAllocSize;   // 0x108
    char pad10c[0x4];
    unsigned int TargetSelectorArray_iSize;   // 0x110
    char pad114[0x4];
    void *spDefaultTargetSelector_m_pObject;   // 0x118
    void *pActiveTargetSelector;   // 0x120
    void *CombatObjectArray_pBuffer;   // 0x128
    unsigned int CombatObjectArray_iAllocSize;   // 0x130
    char pad134[0x4];
    unsigned int CombatObjectArray_iSize;   // 0x138
    char pad13c[0x10];
    unsigned int BehaviorTreeMap_uiSize;   // 0x14c
    unsigned int BehaviorTreeMap_uiFree;   // 0x150
    unsigned int BehaviorTreeMap_uiLastFree;   // 0x154
    void *BehaviorTreeMap_pTerminator;   // 0x158
    char pad160[0x8];
    void *BehaviorTreeMap_pTable;   // 0x168
    unsigned int uiCacheCount;   // 0x170
    char pad174[0x4];
    void *spCachedAttacker_m_pObject;   // 0x178
    void *spCachedTarget_m_pObject;   // 0x180
    bool bFirstUpdate;   // 0x188
    bool bStopCombat;   // 0x189
    bool bStoppingCombat;   // 0x18a
    bool bPaused;   // 0x18b
    bool bInactive;   // 0x18c
    char pad18d[0x3];
};
}
