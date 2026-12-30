#pragma once
// The members of CachedValues by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct CachedValues
{
    float fCachedRadius;   // 0x00
    float fCachedWidth;   // 0x04
    float fCachedLength;   // 0x08
    float fCachedForwardLength;   // 0x0c
    float fCachedDPS;   // 0x10
    float fCachedEyeLevel;   // 0x14
    float fCachedWalkSpeed;   // 0x18
    float fCachedRunSpeed;   // 0x1c
    float fCachedJogSpeed;   // 0x20
    float fCachedFastWalkSpeed;   // 0x24
    unsigned int uiBooleanValues;   // 0x28
    unsigned int iFlags;   // 0x2c
    void *pActorValueCache_pBuffer;   // 0x30
    unsigned int pActorValueCache_iAllocSize;   // 0x38
    char pad3c[0x4];
    unsigned int pActorValueCache_iSize;   // 0x40
    char pad44[0x4];
    void *pPermanentActorValueCache_pBuffer;   // 0x48
    unsigned int pPermanentActorValueCache_iAllocSize;   // 0x50
    char pad54[0x4];
    unsigned int pPermanentActorValueCache_iSize;   // 0x58
    char pad5c[0x4];
};
}
