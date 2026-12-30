#pragma once
// The members of TESConditionItem by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct TESConditionItem
{
    void *pNext;   // 0x00
    float Data_fValue;   // 0x08
    char pad0c[0x4];
    unsigned int Data_hRunOnRef_iBits;   // 0x10
    unsigned int Data_uiDataID;   // 0x14
    unsigned short Data_FunctionData_iFunction;   // 0x18
    char pad1a[0x16];
    char Data_iFlags;   // 0x30
    unsigned char Data_eObject;   // 0x31
    char pad32[0x6];
};
}
