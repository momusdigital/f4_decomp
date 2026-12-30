#pragma once
// The members of BSResourceReloadManager by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSResourceReloadManager
{
    char pad00[0x8];
    void *PendingTextures_pList;   // 0x08
    void *PendingMaterials_pList;   // 0x10
    void *TextureDirectoryMonitor_pThread;   // 0x18
    void *MaterialDirectoryMonitor_pThread;   // 0x20
    unsigned int ListLock_OwningThread;   // 0x28
    unsigned int ListLock_uiLockCount;   // 0x2c
};
}
