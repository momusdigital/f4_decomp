#pragma once
// The members of BGSPerk by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSPerk
{
    char pad00[0x8];
    void *SourceFiles_pArray;   // 0x08
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;   // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;   // 0x1a
    char pad1b[0xd];
    void *strFullName_StringData_pData;   // 0x28
    char pad30[0x8];
    unsigned int uiFileOffset;   // 0x38
    unsigned int uiChunkOffset;   // 0x3c
    unsigned int DescriptionText_uiID;   // 0x40
    char pad44[0xc];
    void *TextureName_pData;   // 0x50
    bool Data_bTrait;   // 0x58
    unsigned char Data_cLevel;   // 0x59
    unsigned char Data_cNumRanks;   // 0x5a
    bool Data_bPlayable;   // 0x5b
    bool Data_bHidden;   // 0x5c
    char pad5d[0x3];
    void *PerkConditions_pHead;   // 0x60
    void *PerkEntries_pBuffer;   // 0x68
    unsigned int PerkEntries_iAllocSize;   // 0x70
    char pad74[0x4];
    unsigned int PerkEntries_iSize;   // 0x78
    char pad7c[0x4];
    void *pNextPerk;   // 0x80
    void *pSound;   // 0x88
    void *SWFFile_pData;   // 0x90
};
}
