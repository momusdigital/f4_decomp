#pragma once
// The members of HUDScreenModel by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct HUDScreenModel
{
    char pad00[0x10];
    void *CustomRendererName_pData;   // 0x10
    void *hModel_pEntry;   // 0x18
};
}
