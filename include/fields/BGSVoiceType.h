#pragma once
// The members of BGSVoiceType by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSVoiceType
{
    char pad00[0x8];
    void *SourceFiles_pArray;   // 0x08
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;   // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;   // 0x1a
    char pad1b[0x5];
    char Data_cFlags;   // 0x20
    char pad21[0x7];
    void *cFormEditorID_pString;   // 0x28
    unsigned short cFormEditorID_sLen;   // 0x30
    unsigned short cFormEditorID_sMaxLen;   // 0x32
    char pad34[0x4];
};
}
