#pragma once
// The members of AIProcess by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct AIProcess
{
    void *pMiddleLow;   // 0x00
    void *pMiddleHigh;   // 0x08
    void *pHigh;   // 0x10
    unsigned int CurrentPackage_PackageLock_OwningThread;   // 0x18
    unsigned int CurrentPackage_PackageLock_uiLockCount;   // 0x1c
    void *CurrentPackage_pPackage;   // 0x20
    void *CurrentPackage_pData;   // 0x28
    unsigned int CurrentPackage_hTarget_iBits;   // 0x30
    int CurrentPackage_iCurrentProcedureIndex;   // 0x34
    float CurrentPackage_fPackageStartTime;   // 0x38
    unsigned int CurrentPackage_iModifiedPackageFlag;   // 0x3c
    unsigned short CurrentPackage_iModifiedInterruptFlag;   // 0x40
    unsigned char CurrentPackage_ucActorPackageFlags;   // 0x42
    unsigned char CurrentPackage_ucPreferredSpeed;   // 0x43
    char pad44[0x4];
    float fHourLastProcessed;   // 0x48
    float fTimeAdjustmentsMade;   // 0x4c
    unsigned int iDateLastProcessed;   // 0x50
    char pad54[0x4];
    void *pCachedValues;   // 0x58
    int iNumberItemsActivate;   // 0x60
    char pad64[0x4];
    void *ObjectList_m_item;   // 0x68
    void *ObjectList_m_pkNext;   // 0x70
    void *GenericLocationsList_m_item;   // 0x78
    void *GenericLocationsList_m_pkNext;   // 0x80
    void *pAcquireObject;   // 0x88
    void *pSavedAcquireObject;   // 0x90
    float fEssentialDownTimer;   // 0x98
    float fDeathTime;   // 0x9c
    float fTrackedDamage;   // 0xa0
    char pada4[0x4];
    void *pItemBeingUsed;   // 0xa8
    float fCombatDelayTimer_fStartTime;   // 0xb0
    float fCombatDelayTimer_fTargetTime;   // 0xb4
    unsigned int hFollowTarget_iBits;   // 0xb8
    unsigned int hTarget_iBits;   // 0xbc
    unsigned int hGenericLocation_iBits;   // 0xc0
    unsigned int hGenericSecondLocation_iBits;   // 0xc4
    void *pTargetFormList;   // 0xc8
    unsigned int CurrentSpeakingTopicID;   // 0xd0
    unsigned int hPatrolLocation_iBits;   // 0xd4
    unsigned int hIdleTarget_iBits;   // 0xd8
    short sFormListNumb;   // 0xdc
    unsigned char ucLowProcessFlags;   // 0xde
    unsigned char ucProcessLevel;   // 0xdf
    bool bSkippedTimeStampForPathing;   // 0xe0
    bool bIgnoringCombat;   // 0xe1
    bool bEndAlarmOnActor;   // 0xe2
    bool bEscortingPlayer;   // 0xe3
    bool bUpdateEditorDeadModel;   // 0xe4
    bool bEditorDeadActive;   // 0xe5
    bool InitializingPosition;   // 0xe6
    char pade7[0x1];
};
}
