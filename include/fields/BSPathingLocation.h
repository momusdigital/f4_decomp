#pragma once
// The members of BSPathingLocation by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSPathingLocation
{
    float Location_x;   // 0x00
    float Location_y;   // 0x04
    float Location_z;   // 0x08
    char pad0c[0x4];
    void *pNavMesh;   // 0x10
    void *pNavMeshes;   // 0x18
    void *spCell_pPtr;   // 0x20
    unsigned short usTriangle;   // 0x28
    unsigned char uiFlags;   // 0x2a
    unsigned char uiClientData;   // 0x2b
    char pad2c[0x4];
};
}
