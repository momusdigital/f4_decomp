#pragma once
// The members of PipboyArray by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct PipboyArray
{
    char pad00[0x8];
    unsigned int uiId;   // 0x08
    bool IsDirtyToGame;   // 0x0c
    bool IsDirtyToCompanion;   // 0x0d
    char pad0e[0x2];
    void *pParentValue;   // 0x10
    void *Elements_pBuffer;   // 0x18
    unsigned int Elements_iAllocSize;   // 0x20
    char pad24[0x4];
    unsigned int Elements_iSize;   // 0x28
    char pad2c[0x10];
    unsigned int AddedElementsIds_uiSize;   // 0x3c
    unsigned int AddedElementsIds_uiFree;   // 0x40
    unsigned int AddedElementsIds_uiLastFree;   // 0x44
    void *AddedElementsIds_pTerminator;   // 0x48
    char pad50[0x8];
    void *AddedElementsIds_pTable;   // 0x58
    void *RemovedElementIds_pBuffer;   // 0x60
    unsigned int RemovedElementIds_iAllocSize;   // 0x68
    char pad6c[0x4];
    unsigned int RemovedElementIds_iSize;   // 0x70
    char pad74[0x4];
    bool bNewlyCreated;   // 0x78
    char pad79[0x7];
};
}
