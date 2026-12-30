#pragma once
// The members of BGSReferenceEffect by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSReferenceEffect
{
    char pad00[0x8];
    void *SourceFiles_pArray;   // 0x08
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;   // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;   // 0x1a
    char pad1b[0x5];
    void *tData_pArtObject;   // 0x20
    void *tData_pEffectShader;   // 0x28
    unsigned int tData_uiFlags;   // 0x30
    char pad34[0x4];
};
}
