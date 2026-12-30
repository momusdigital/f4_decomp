#pragma once
// The members of PathingDoor by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct PathingDoor
{
    char pad00[0x8];
    unsigned int uiRefCount;   // 0x08
    char pad0c[0x4];
    unsigned int DoorID;   // 0x10
    unsigned int hDoor_iBits;   // 0x14
    float ThisSideDoorLoc_Location_x;   // 0x18
    float ThisSideDoorLoc_Location_y;   // 0x1c
    float ThisSideDoorLoc_Location_z;   // 0x20
    char pad24[0x4];
    void *ThisSideDoorLoc_pNavMesh;   // 0x28
    void *ThisSideDoorLoc_pNavMeshes;   // 0x30
    void *ThisSideDoorLoc_spCell_pPtr;   // 0x38
    unsigned short ThisSideDoorLoc_usTriangle;   // 0x40
    unsigned char ThisSideDoorLoc_uiFlags;   // 0x42
    unsigned char ThisSideDoorLoc_uiClientData;   // 0x43
    char pad44[0x4];
    float OtherSideDoorLoc_Location_x;   // 0x48
    float OtherSideDoorLoc_Location_y;   // 0x4c
    float OtherSideDoorLoc_Location_z;   // 0x50
    char pad54[0x4];
    void *OtherSideDoorLoc_pNavMesh;   // 0x58
    void *OtherSideDoorLoc_pNavMeshes;   // 0x60
    void *OtherSideDoorLoc_spCell_pPtr;   // 0x68
    unsigned short OtherSideDoorLoc_usTriangle;   // 0x70
    unsigned char OtherSideDoorLoc_uiFlags;   // 0x72
    unsigned char OtherSideDoorLoc_uiClientData;   // 0x73
    char pad74[0x4];
};
}
