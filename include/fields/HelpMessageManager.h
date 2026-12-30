#pragma once
// The members of HelpMessageManager by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct HelpMessageManager
{
    char pad00[0x8];
    unsigned int uiCurrInputTimeCount;   // 0x08
    char pad0c[0x14];
    void *ActiveArray_pBuffer;   // 0x20
    unsigned int ActiveArray_iAllocSize;   // 0x28
    char pad2c[0x4];
    unsigned int ActiveArray_iSize;   // 0x30
    char pad34[0x4];
    unsigned int uiCurrentMessageIndex;   // 0x38
    int iCurrentMessageGroup;   // 0x3c
    unsigned int HelpMessageArrayLock_OwningThread;   // 0x40
    unsigned int HelpMessageArrayLock_uiLockCount;   // 0x44
    bool QueueRefreshDescriptions;   // 0x48
    char pad49[0x7];
};
}
