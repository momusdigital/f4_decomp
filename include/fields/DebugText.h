#pragma once
// The members of DebugText by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct DebugText
{
    char pad00[0x8];
    void *xFloatingTextList_m_pkHead;   // 0x08
    void *xFloatingTextList_m_pkTail;   // 0x10
    unsigned int xFloatingTextList_m_kAllocator_m_uiCount;   // 0x18
    char pad1c[0x4];
    void *xPrintData_pBuffer;   // 0x20
    unsigned int xPrintData_iAllocSize;   // 0x28
    char pad2c[0x4];
    unsigned int xPrintData_iSize;   // 0x30
    char pad34[0x4];
    unsigned int PrintLock_OwningThread;   // 0x38
    unsigned int PrintLock_uiLockCount;   // 0x3c
    int iFontHeight;   // 0x40
    char pad44[0x1c];
};
}
