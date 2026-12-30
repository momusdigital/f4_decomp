#pragma once
// The members of BGSInventoryItem by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSInventoryItem
{
    void *pObject;   // 0x00
    void *spStackData_pPtr;   // 0x08
};
}
