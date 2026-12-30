#pragma once
// The members of BGSCameraPath by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSCameraPath
{
    char pad00[0x8];
    void *SourceFiles_pArray;   // 0x08
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;   // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;   // 0x1a
    char pad1b[0x5];
    void *Conditions_pHead;   // 0x20
    void *ShotList_m_item;   // 0x28
    void *ShotList_m_pkNext;   // 0x30
    unsigned char data_cFlags;   // 0x38
    char pad39[0x7];
    void *pChildPaths;   // 0x40
    void *pParentPath;   // 0x48
    void *pPrevPath;   // 0x50
};
}
