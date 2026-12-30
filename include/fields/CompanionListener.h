#pragma once
// The members of CompanionListener by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct CompanionListener
{
    char pad00[0x8];
    unsigned int uiRefCount;   // 0x08
    char pad0c[0x4];
    void *pCommandText;   // 0x10
    char pad18[0x9];
    bool _IsEnabled_OptionalValue_hasValue;   // 0x21
    char pad22[0x2];
    unsigned int _IsEnabled_DataLock_OwningThread;   // 0x24
    unsigned int _IsEnabled_DataLock_uiLockCount;   // 0x28
    char pad2c[0x4];
};
}
