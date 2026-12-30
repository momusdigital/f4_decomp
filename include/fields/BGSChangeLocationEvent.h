#pragma once
// The members of BGSChangeLocationEvent by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSChangeLocationEvent
{
    unsigned int hActor_iBits;   // 0x00
    char pad04[0x4];
    void *pOldLocation;   // 0x08
    void *pNewLocation;   // 0x10
};
}
