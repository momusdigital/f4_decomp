#pragma once
// The members of MemoryLevelManager by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct MemoryLevelManager
{
    unsigned int uiLowMemoryLevelLoading;   // 0x00
    unsigned int uiLowMemoryLevelIdle;   // 0x04
    unsigned int uiLowMemoryLevelIdleCritical;   // 0x08
    unsigned int uiLowMemoryBufferSize;   // 0x0c
    bool SubOptimal;   // 0x10
    bool CloseToLow;   // 0x11
    bool bBackgroundThreadOOM;   // 0x12
    char pad13[0x1];
};
}
