#pragma once
// The members of ActorPackage by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct ActorPackage
{
    unsigned int PackageLock_OwningThread;   // 0x00
    unsigned int PackageLock_uiLockCount;   // 0x04
    void *pPackage;   // 0x08
    void *pData;   // 0x10
    unsigned int hTarget_iBits;   // 0x18
    int iCurrentProcedureIndex;   // 0x1c
    float fPackageStartTime;   // 0x20
    unsigned int iModifiedPackageFlag;   // 0x24
    unsigned short iModifiedInterruptFlag;   // 0x28
    unsigned char ucActorPackageFlags;   // 0x2a
    unsigned char ucPreferredSpeed;   // 0x2b
    char pad2c[0x4];
};
}
