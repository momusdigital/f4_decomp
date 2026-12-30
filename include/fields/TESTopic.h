#pragma once
// The members of TESTopic by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct TESTopic
{
    char pad00[0x8];
    void *SourceFiles_pArray;   // 0x08
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;   // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;   // 0x1a
    char pad1b[0xd];
    void *strFullName_StringData_pData;   // 0x28
    char m_Data_cFlags;   // 0x30
    char m_Data_type;   // 0x31
    unsigned short m_Data_iSubtype;   // 0x32
    unsigned int m_uiPriorityAndJournalIndex;   // 0x34
    void *pOwnerBranch;   // 0x38
    void *pOwnerQuest;   // 0x40
    void *pSubtypeKeyword;   // 0x48
    void *pTopicInfosA;   // 0x50
    void *pInfoTree;   // 0x58
    unsigned int uiNumTopicInfos;   // 0x60
    unsigned int uiTopicInfoAllocSize;   // 0x64
    unsigned int uiFirstFileOffset;   // 0x68
    char pad6c[0x4];
    void *cFormEditorID_pData;   // 0x70
};
}
