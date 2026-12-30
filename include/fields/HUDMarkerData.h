#pragma once
// The members of HUDMarkerData by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct HUDMarkerData
{
    unsigned int hMarkerTarget_iBits;   // 0x00
    float tMarkerLocation_x;   // 0x04
    float tMarkerLocation_y;   // 0x08
    float tMarkerLocation_z;   // 0x0c
    float MovieCoords_x;   // 0x10
    float MovieCoords_y;   // 0x14
    float fHeading;   // 0x18
    float fDistanceToPlayerSqr;   // 0x1c
    float fMarkerDisplayDistance;   // 0x20
    int eMarkerIconType;   // 0x24
    int eRelativeMarkerHeight;   // 0x28
    int eMapMarkerSubCategories;   // 0x2c
    int eMapMarkerType;   // 0x30
    bool bShowFloatingQuestMarker;   // 0x34
    bool bHostile;   // 0x35
    char pad36[0x2];
};
}
