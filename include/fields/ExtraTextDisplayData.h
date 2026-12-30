#pragma once
// The members of ExtraTextDisplayData by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct ExtraTextDisplayData
{
    char pad00[0x8];
    void *pNext;   // 0x08
    unsigned short usFlags;   // 0x10
    unsigned char cEtype;   // 0x12
    char pad13[0x5];
    void *DisplayName_pData;   // 0x18
    void *pDisplayNameText;   // 0x20
    void *pOwnerQuest;   // 0x28
    unsigned int uiOwnerInstance;   // 0x30
    char pad34[0x4];
    void *pTextPairA;   // 0x38
    unsigned short usCustomNameLength;   // 0x40
    char pad42[0x6];
};
}
