#pragma once
// The members of TESQuest by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct TESQuest
{
    char pad00[0x8];
    void *SourceFiles_pArray;   // 0x08
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;   // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;   // 0x1a
    char pad1b[0x5];
    unsigned int iLastVisitorID;   // 0x20
    char pad24[0xc];
    void *strFullName_StringData_pData;   // 0x30
    void *InstanceDataA_pBuffer;   // 0x38
    unsigned int InstanceDataA_iAllocSize;   // 0x40
    char pad44[0x4];
    unsigned int InstanceDataA_iSize;   // 0x48
    char pad4c[0x4];
    unsigned int uiCurrentInstanceID;   // 0x50
    char pad54[0x4];
    void *FileOffsetA_pBuffer;   // 0x58
    unsigned int FileOffsetA_iAllocSize;   // 0x60
    char pad64[0x4];
    unsigned int FileOffsetA_iSize;   // 0x68
    char pad6c[0x4];
    void *pAliasesA_pBuffer;   // 0x70
    unsigned int pAliasesA_iAllocSize;   // 0x78
    char pad7c[0x4];
    unsigned int pAliasesA_iSize;   // 0x80
    char pad84[0x10];
    unsigned int pAliasedLocMap_uiSize;   // 0x94
    unsigned int pAliasedLocMap_uiFree;   // 0x98
    unsigned int pAliasedLocMap_uiLastFree;   // 0x9c
    void *pAliasedLocMap_pTerminator;   // 0xa0
    char pada8[0x8];
    void *pAliasedLocMap_pTable;   // 0xb0
    void *hAliasedHandlesA_pBuffer;   // 0xb8
    unsigned int hAliasedHandlesA_iAllocSize;   // 0xc0
    char padc4[0x4];
    unsigned int hAliasedHandlesA_iSize;   // 0xc8
    char padcc[0x4];
    unsigned int AliasAccessLock_uiWriterThread;   // 0xd0
    unsigned int AliasAccessLock_uiLock;   // 0xd4
    void *pNonDormantLocation;   // 0xd8
    void *pQuestCompleteXPGlobal;   // 0xe0
    void *cSWFFile_pData;   // 0xe8
    float data_fQuestDelayTime;   // 0xf0
    unsigned short data_usFlags;   // 0xf4
    unsigned char data_ucPriority;   // 0xf6
    unsigned char data_ucQuestType;   // 0xf7
    unsigned int uiEventID;   // 0xf8
    char padfc[0x4];
    void *m_listStages_pBuffer;   // 0x100
    unsigned int m_listStages_iAllocSize;   // 0x108
    char pad10c[0x4];
    unsigned int m_listStages_iSize;   // 0x110
    char pad114[0x4];
    void *m_listObjectives_pBuffer;   // 0x118
    unsigned int m_listObjectives_iAllocSize;   // 0x120
    char pad124[0x4];
    unsigned int m_listObjectives_iSize;   // 0x128
    char pad12c[0xc];
    void *StageTable_pTableA;   // 0x138
    unsigned int StageTable_uiSize;   // 0x140
    unsigned int StageTable_uiMask;   // 0x144
    unsigned int StageTable_uiAvail;   // 0x148
    unsigned int StageTable_uiLastFree;   // 0x14c
    char pad150[0x8];
    void *ObjectiveTable_pTableA;   // 0x158
    unsigned int ObjectiveTable_uiSize;   // 0x160
    unsigned int ObjectiveTable_uiMask;   // 0x164
    unsigned int ObjectiveTable_uiAvail;   // 0x168
    unsigned int ObjectiveTable_uiLastFree;   // 0x16c
    char pad170[0x8];
    void *AliasesTable_pTableA;   // 0x178
    unsigned int AliasesTable_uiSize;   // 0x180
    unsigned int AliasesTable_uiMask;   // 0x184
    unsigned int AliasesTable_uiAvail;   // 0x188
    unsigned int AliasesTable_uiLastFree;   // 0x18c
    void *objConditions_pHead;   // 0x190
    void *StoryManagerConditions_pHead;   // 0x198
    char pad1a0[0xf0];
    void *ScenesA_pBuffer;   // 0x290
    unsigned int ScenesA_iAllocSize;   // 0x298
    char pad29c[0x4];
    unsigned int ScenesA_iSize;   // 0x2a0
    char pad2a4[0x4];
    void *pTextGlobalA;   // 0x2a8
    unsigned int uiTotalRefsAliased;   // 0x2b0
    unsigned short usCurrentStage;   // 0x2b4
    bool bAlreadyRun;   // 0x2b6
    char pad2b7[0x1];
    void *cFormEditorID_pString;   // 0x2b8
    unsigned short cFormEditorID_sLen;   // 0x2c0
    unsigned short cFormEditorID_sMaxLen;   // 0x2c2
    char pad2c4[0x4];
    void *pStartEventData;   // 0x2c8
    void *spPromoteTask_m_pObject;   // 0x2d0
    void *PromotedRefsArray_pBuffer;   // 0x2d8
    unsigned int PromotedRefsArray_iAllocSize;   // 0x2e0
    char pad2e4[0x4];
    unsigned int PromotedRefsArray_iSize;   // 0x2e8
    char pad2ec[0x4];
};
}
