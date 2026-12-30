#pragma once
// The members of GridCellArray by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct GridCellArray
{
    char pad00[0x8];
    int iCenterX;   // 0x08
    int iCenterY;   // 0x0c
    unsigned int iDimension;   // 0x10
    char pad14[0x4];
    void *pGridCellA;   // 0x18
    unsigned int CellAttachDetachQueueDisabled;   // 0x20
    char pad24[0x4];
    void *QueuedAttachA_pBuffer;   // 0x28
    unsigned int QueuedAttachA_iAllocSize;   // 0x30
    char pad34[0x4];
    unsigned int QueuedAttachA_iSize;   // 0x38
    char pad3c[0x4];
    void *QueuedDetachA_pBuffer;   // 0x40
    unsigned int QueuedDetachA_iAllocSize;   // 0x48
    char pad4c[0x4];
    unsigned int QueuedDetachA_iSize;   // 0x50
    char pad54[0x4];
    float WorldCenter_x;   // 0x58
    float WorldCenter_y;   // 0x5c
    float WorldCenter_z;   // 0x60
    bool bLandAttached;   // 0x64
    char pad65[0x3];
};
}
