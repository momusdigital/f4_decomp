#pragma once
// The members of BGSSoundOutput by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSSoundOutput
{
    char pad00[0x8];
    void *SourceFiles_pArray;   // 0x08
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;   // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;   // 0x1a
    char pad1b[0xd];
    void *pAttenuation;   // 0x28
    void *pSpeakerOutputArrays;   // 0x30
    void *pEffectChain;   // 0x38
    unsigned int uiFlags;   // 0x40
    int eMode;   // 0x44
    unsigned short uiStaticAttenuation;   // 0x48
    char pad4a[0x6];
};
}
