#pragma once
// The members of BGSStoryManagerQuestNode by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSStoryManagerQuestNode
{
    char pad00[0x8];
    void *SourceFiles_pArray;   // 0x08
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;   // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;   // 0x1a
    char pad1b[0x5];
    unsigned int iLastVisitorID;   // 0x20
    char pad24[0x4];
    void *pParent;   // 0x28
    void *pPrevSibling;   // 0x30
    unsigned int iMaxQuests;   // 0x38
    unsigned int iFlags;   // 0x3c
    void *Conditions_pHead;   // 0x40
    void *Children_pBuffer;   // 0x48
    unsigned int Children_iAllocSize;   // 0x50
    char pad54[0x4];
    unsigned int Children_iSize;   // 0x58
    char pad5c[0x10];
    unsigned int PerQuestFlags_uiSize;   // 0x6c
    unsigned int PerQuestFlags_uiFree;   // 0x70
    unsigned int PerQuestFlags_uiLastFree;   // 0x74
    void *PerQuestFlags_pTerminator;   // 0x78
    char pad80[0x8];
    void *PerQuestFlags_pTable;   // 0x88
    char pad90[0xc];
    unsigned int PerQuestHoursUntilReset_uiSize;   // 0x9c
    unsigned int PerQuestHoursUntilReset_uiFree;   // 0xa0
    unsigned int PerQuestHoursUntilReset_uiLastFree;   // 0xa4
    void *PerQuestHoursUntilReset_pTerminator;   // 0xa8
    char padb0[0x8];
    void *PerQuestHoursUntilReset_pTable;   // 0xb8
    unsigned int uiNumQuestsToStart;   // 0xc0
    char padc4[0x4];
    void *ChildrenLastRunA_pBuffer;   // 0xc8
    unsigned int ChildrenLastRunA_iAllocSize;   // 0xd0
    char padd4[0x4];
    unsigned int ChildrenLastRunA_iSize;   // 0xd8
    char paddc[0x4];
};
}
