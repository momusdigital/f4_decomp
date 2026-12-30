#pragma once
// The members of MovementPathManagerArbiter by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct MovementPathManagerArbiter
{
    char pad00[0x8];
    unsigned int uiRefCount;   // 0x08
    char pad0c[0x4];
    void *pMovementState;   // 0x10
    char pad18[0x10];
    void *pAgentsA_pBuffer;   // 0x28
    unsigned int pAgentsA_iAllocSize;   // 0x30
    char pad34[0x4];
    unsigned int pAgentsA_iSize;   // 0x38
    char pad3c[0x4];
    void *pRegisterInterface;   // 0x40
    int eState;   // 0x48
    char pad4c[0x4];
    void *spRequest_pPtr;   // 0x50
    void *spPath_pPtr;   // 0x58
    void *spMessageQueue_pPtr;   // 0x60
    unsigned int Lock_uiWriterThread;   // 0x68
    unsigned int Lock_uiLock;   // 0x6c
    unsigned int MyID;   // 0x70
    char pad74[0x4];
    void *pDataTracker;   // 0x78
};
}
