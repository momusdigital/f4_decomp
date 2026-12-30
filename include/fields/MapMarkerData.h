#pragma once
// The members of MapMarkerData by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct MapMarkerData
{
    char pad00[0x8];
    void *LocationName_strFullName_StringData_pData;   // 0x08
    unsigned char cFlags;   // 0x10
    unsigned char cOriginalFlags;   // 0x11
    unsigned short sType;   // 0x12
    char pad14[0x4];
};
}
