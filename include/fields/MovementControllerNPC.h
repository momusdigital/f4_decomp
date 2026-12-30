#pragma once
// The members of MovementControllerNPC by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct MovementControllerNPC
{
    char pad00[0x8];
    unsigned int uiRefCount;   // 0x08
    char pad0c[0x1c];
    unsigned int spArbitersA_iSize;   // 0x28
    char pad2c[0x14];
    unsigned int spAgentsA_iSize;   // 0x40
    char pad44[0xbc];
    unsigned int Interfaces_iSize;   // 0x100
    char pad104[0x4];
    unsigned int InterfacesLock_uiWriterThread;   // 0x108
    unsigned int InterfacesLock_uiLock;   // 0x10c
    unsigned int MyID;   // 0x110
    char pad114[0x4];
    void *pDataTracker;   // 0x118
    char pad120[0x30];
    unsigned int MessageLock_OwningThread;   // 0x150
    unsigned int MessageLock_uiLockCount;   // 0x154
    void *spMessagesA_pBuffer;   // 0x158
    unsigned int spMessagesA_iAllocSize;   // 0x160
    char pad164[0x4];
    unsigned int spMessagesA_iSize;   // 0x168
    char pad16c[0x4];
    void *WarpToMessagesA_pBuffer;   // 0x170
    unsigned int WarpToMessagesA_iAllocSize;   // 0x178
    char pad17c[0x4];
    unsigned int WarpToMessagesA_iSize;   // 0x180
    char pad184[0x4];
    void *spIdleMessage_pPtr;   // 0x188
    void *pActor;   // 0x190
    int eMovementType;   // 0x198
    int eQueuedChange;   // 0x19c
    bool bFlying;   // 0x1a0
    bool bControlsDriven;   // 0x1a1
    bool bDirectControl;   // 0x1a2
    bool bPlannerDirectControl;   // 0x1a3
    bool bSetLoaded;   // 0x1a4
    bool bFullSetLoaded;   // 0x1a5
    bool bStaticPath;   // 0x1a6
    bool bCurrentlyInSmallDeltaUpdate;   // 0x1a7
};
}
