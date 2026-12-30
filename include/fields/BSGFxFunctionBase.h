#pragma once
// The members of BSGFxFunctionBase by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSGFxFunctionBase
{
    char pad00[0x8];
    void *pHandler_pObject;   // 0x08
    void *FuncName_pData;   // 0x10
    void *rOwner;   // 0x18
};
}
