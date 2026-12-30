#pragma once
// The members of EXTERIOR_DATA by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct EXTERIOR_DATA
{
    int iCellX;   // 0x00
    int iCellY;   // 0x04
    void *pMaxHeightData;   // 0x08
    void *pLODVisData;   // 0x10
    float MaxHeight;   // 0x18
    float fWorldX;   // 0x1c
    float fWorldY;   // 0x20
    char cLandHideFlags;   // 0x24
    char pad25[0x3];
};
}
