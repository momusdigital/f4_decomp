#pragma once
// The members of TESGlobal by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct TESGlobal
{
    char pad00[0x8];
    void *SourceFiles_pArray;   // 0x08
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;   // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;   // 0x1a
    char pad1b[0x5];
    void *cFormEditorID_pString;   // 0x20
    unsigned short cFormEditorID_sLen;   // 0x28
    unsigned short cFormEditorID_sMaxLen;   // 0x2a
    char pad2c[0x4];
    float fValue;   // 0x30
    char pad34[0x4];
};
}
