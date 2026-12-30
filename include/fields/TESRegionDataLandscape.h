#pragma once
// The members of TESRegionDataLandscape by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct TESRegionDataLandscape
{
    char pad00[0x8];
    bool bOverride;   // 0x08
    bool bIgnore;   // 0x09
    unsigned char cPriority;   // 0x0a
    char pad0b[0x5];
    void *pCanopyShadowTexture;   // 0x10
};
}
